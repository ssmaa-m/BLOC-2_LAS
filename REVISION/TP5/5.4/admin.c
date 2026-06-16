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

#define KEY  369
#define PERM 0666 

struct ECRAN {
    int LastCreate;
    int LastCall;
};

int main (int argc , char* argv[]) {

    if(argc != 2){
        printf("Veuillez choisir entre ces deux options : -d | -c\n");
        exit(1);
    }


    if(strcmp(argv[1],"-c") == 0){

        // ON CREE LA MEMOIRE
        int IdMemoire           = sshmget(KEY, sizeof(struct ECRAN), IPC_CREAT | PERM);
        struct ECRAN *memoire   = sshmat(IdMemoire);

        // ON INITIALISE LA MEMOIRE
        memoire->LastCreate = 0;
        memoire->LastCall   = 0;

        // ON CREE ET INITIALISE LES SEMAPHORE
        int IdSemaphore    = semget(KEY, 1, IPC_CREAT | PERM);
        semctl(IdSemaphore, 0, SETVAL, 1);

        // DETACHER 
        sshmdt(memoire);
    } 

    if(strcmp(argv[1],"-d") == 0){
        int IdMemoire          = sshmget(KEY, sizeof(struct ECRAN), 0);
        struct ECRAN *memoire  = sshmat(IdMemoire);

        sshmdt(memoire);
        sshmdelete(IdMemoire);

        int IdSemaphore = semget(KEY, 1, 0);
        sem_delete(IdSemaphore);
    }
}