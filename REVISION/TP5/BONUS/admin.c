#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <string.h>

#include "utils.h"

#define KEY  370
#define PERM 0666
#define MAX  11

int main (int argc , char* argv[]) {

    if(argc != 2){
        printf("Erreur Arguments.");
        exit(1);
    }

    if(strcmp(argv[1], "-c") == 0){
        
        // CREE LA MEMOIRE PARTAGER
        int IdMemoire = sshmget(KEY, MAX, IPC_CREAT | PERM);
        char* memoire = sshmat(IdMemoire);

        // INITIALISER LA MEMOIRE
        *memoire = '\0';

        // CREE LES SEMAPHORE
        int IdSemaphore = semget(KEY, 2, IPC_CREAT | PERM);
        
        // LE CLIENT N'A PAS ENCORE FINI D'ECRIRE
        semctl(IdSemaphore, 0, SETVAL, 0);
        // LE SERVEUR N'A PAS ENCORE FINI LA TRANSFORMATION
        semctl(IdSemaphore, 1, SETVAL, 0);


        shmdt(memoire);
    }

    if(strcmp(argv[1], "-d") == 0){
        
        // RECUPERER LA MEMOIRE
        int IdMemoire = sshmget(KEY, MAX, 0);

        // LA SUPPRIMER
        sshmdelete(IdMemoire);

        int IdSemaphore = semget(KEY, 2, 0);
        sem_delete(IdSemaphore);
    }
}