#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#include "utils_v1.h"
#include "server.h"

volatile sig_atomic_t end = 0;

// VARIABLE GLOBAL
int IdMemoire = 0;
struct clients *memoire = NULL;
int IdSemaphore = 0;

void clientHandler(void *sockfdArg)
{
    // TODO

}

int initSocketServer(int port)
{
    struct sockaddr_in addr;
    int sockfd = ssocket();

    sbind(port, sockfd);
    slisten(sockfd, BACKLOG);
    printf("Le serveur tourne sur le port %d\n", port);
    return sockfd;
}

void sigint_handler()
{
    printf("Fin serveur - Affichage des clients\n");
    end = 1;
}

void showSharedMemory(struct clients *ptrclients) {
    printf("Nb clients : %d\n", ptrclients->nbClients);
    for(int i = 0; i < ptrclients->nbClients; i++){
        printf("Client name : %s\n", ptrclients->clients[i].name);
        printf("Client sockfd : %d\n", ptrclients->clients[i].sockfd);
    }
    sem_delete(IdSemaphore);
    sshmdt(memoire);
    sshmdelete(IdMemoire);
}

int main(int argc, char *arg[])
{
    struct clients *ptrclients;
    int nbClient = 0;

    ssigaction(SIGINT, sigint_handler);

    // CREATION DU SOCKET
    int sockfd = initSocketServer(9090);

    // CREATION DE LA MEMOIRE PARTAGER
    IdMemoire   = sshmget(KEY, sizeof(struct clients), IPC_CREAT | PERM);
    memoire     = sshmat(IdMemoire);

    memoire->nbClients = 0;

    // CREATION DU SEMAPHORE
    IdSemaphore = sem_create(KEY, 1, IPC_CREAT | PERM, 1);


    while (1)
    {
        int newsockfd = accept(sockfd, NULL, NULL);

        // A CHAQUE CONNEXION
        if (newsockfd > 0) {
            int Child = sfork();

            if(Child == 0){
                // FILS
                char nom[MAX_SIZE];
                sread(newsockfd, nom, MAX_SIZE);

                sem_down0(IdSemaphore);
                printf("Nom client reçu : %s\n", nom);
                strcpy(memoire->clients[memoire->nbClients].name, nom);
                memoire->clients[memoire->nbClients].sockfd = newsockfd;
                memoire->nbClients++;
                sem_up0(IdSemaphore);


                sclose(newsockfd);
                exit(0);
            }

        }

        if (end == 1) {
            showSharedMemory(memoire);
            break;
        }
    }

    sclose(sockfd);
    return 0;
}
