#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/shm.h>
#include <sys/ipc.h>

#include "utils.h"

#define KEY  487
#define PERM 0666

// VARIABLE GLOBAL
int fd[2];
int IdMemoire   = 0;
int* memoire    = NULL;
int IdSemaphore = 0;
volatile sig_atomic_t fin = 0;

void handler (int signal) {
    int temperature = randomIntBetween(10, 40);
    sem_down0(IdSemaphore);
    *memoire = temperature;
    sem_up0(IdSemaphore);
    swrite(fd[1], &temperature,sizeof(int));
}

void handler3 (int signal) {
    fin = 1;
}

int main () {
    ssigaction(SIGINT, handler3);

    // CREATION DU PIPE
    spipe(fd);

    // CREATION MEMOIRE PARTAGER
    IdMemoire = sshmget(KEY, sizeof(int), IPC_CREAT | PERM);
    memoire  = sshmat(IdMemoire);

    // CREATION DU SEMAPHORE
    IdSemaphore = sem_create(KEY, 1, IPC_CREAT | PERM, 1);

    // CREATION DU FILS
    int Child = sfork();

    if(Child == 0){
        // FILS
        sclose(fd[0]);

        // ATTEND LE SIGNAL
        ssigaction(SIGUSR1, handler);
        while(1){

            pause();


            if(fin == 1){
                break;
            }

            sem_down0(IdSemaphore);
            printf("CAPTEUR : température envoyée = %d\n", *memoire);
            sem_up0(IdSemaphore);
            
        }
        printf("CAPTEUR ARRETE\n");
        sclose(fd[1]);
        exit(0);

    } else {
        // PERE
        sclose(fd[1]);
        while (1) {


            if(fin == 1){
                break;
            }

            skill(Child, SIGUSR1);

            int reponse;
            int read = sread(fd[0], &reponse, sizeof(int));

            if(read == 0){
                break;
            }

            printf("STATION : température reçue = %d\n", reponse);

            sem_down0(IdSemaphore);
            printf("MEMOIRE : %d\n", *memoire);
            sem_up0(IdSemaphore);

            sleep(2);
        }
        sclose(fd[0]);
        swaitpid(Child, NULL, 0);
        sem_delete(IdSemaphore);
        sshmdt(memoire);
        sshmdelete(IdMemoire);
        printf("FIN PROPRE DU PROGRAMME.\n");
        exit(0);
    }
}