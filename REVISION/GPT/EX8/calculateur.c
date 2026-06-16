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

#define KEY  598
#define PERM 0666

int main () {

    // CREATION DU PIPE
    int Fd[2];
    spipe(Fd);

    // CREATION DE LA MEMOIRE
    int IdMemoire = sshmget(KEY, sizeof(int), IPC_CREAT | PERM);
    int* memoire = sshmat(IdMemoire);

    // CREATION DU SEMAPHORE
    int IdSemaphore = sem_create(KEY, 1, IPC_CREAT | PERM, 0);

    int Child = sfork();

    if(Child == 0){
        // FILS
        close(Fd[0]);
        int cmp = 0;
        int somme = 0;
        while (cmp < 5) {
            sem_down0(IdSemaphore);
            somme += *memoire;
            cmp++;
        }
        swrite(Fd[1], &somme, sizeof(int));
        close(Fd[1]);
        exit(0);
    } else {
        // PERE
        close(Fd[1]);
        int cmp = 0;
        while (cmp < 5) {
            int nombre = randomIntBetween(0, 100);
            printf("NOMBRE ENVOYER : %d\n", nombre);
            *memoire = nombre;
            sem_up0(IdSemaphore);
            cmp++;
        }
        int reponse = 0;
        sread(Fd[0], &reponse, sizeof(int));
        printf("PERE : somme recu = %d\n" , reponse);
        close(Fd[0]);
    }
    swaitpid(Child, NULL, 0);
    sem_delete(IdSemaphore);
    sshmdt(memoire);
    sshmdelete(IdMemoire);
    exit(0);
}