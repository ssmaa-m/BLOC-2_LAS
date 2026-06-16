#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <unistd.h>

#include "utils.h"

#define KEY  371
#define PERM 0666

struct Memoire {
    pid_t Pid_AIGUILLAGE;
    pid_t Pid_TRAIN;
};

int main (int argc , char* argv[]) {

    if(argc != 2 || (strcmp(argv[1], "-c") != 0 && strcmp(argv[1], "-d") != 0)){
        printf("Erreur Arguments.\n");
        printf("Vous devez utiliser -c pour cree et initialiser les IPC.\n");
        printf("Vous devez utiliser -d pour detruit les IPC.\n");
        exit(1);
    }

    if(strcmp(argv[1], "-c") == 0){
        
        // CREATION DE LA MEMOIRE
        int IdMemoire           = sshmget(KEY, sizeof(struct Memoire), IPC_CREAT | IPC_EXCL | PERM);

        if(IdMemoire == -1){
            printf("IPC already created.\n");
            exit(1);
        }

        struct Memoire *memoire = sshmat(IdMemoire);

        // INITIALISATION DE LA MEMOIRE
        memoire->Pid_AIGUILLAGE = 0;
        memoire->Pid_TRAIN      = 0;

        // CREATION DU SEMAPHORE
        int IdSemaphore = semget(KEY, 1, IPC_CREAT | IPC_EXCL | PERM);

        if(IdSemaphore == -1){
            printf("IPC already created.\n");
            exit(1);
        }

        semctl(IdSemaphore, 0, SETVAL, 1);

        sshmdt(memoire);
    }

    if(strcmp(argv[1], "-d") == 0){

        // RECUPERATION DE LA MEMOIRE
        int IdMemoire           = sshmget(KEY, sizeof(struct Memoire),0);

        if(IdMemoire == -1){
            printf("IPCs not existing.\n");
            exit(1);
        }

        // DELETE LA MEMOIRE PARTAGER
        sshmdelete(IdMemoire);

        // RECUPERATION DU SEMAPHORE
        int IdSemaphore = semget(KEY,1,0);

        if(IdSemaphore == -1){
            printf("IPCs not existing.\n");
            exit(1);
        }

        // DELETE LE SEMAPHORE
        sem_delete(IdSemaphore);
    }

}