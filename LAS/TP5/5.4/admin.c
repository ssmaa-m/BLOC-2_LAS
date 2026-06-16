#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/sem.h>

#include "utils.h"

#define KEY  369
#define KEY_SEM 1234
#define PERM 0666

struct data {
    int ticket_prochain;
    int ticket_en_cours;
};

int main () {

    int memoire = shmget(KEY , sizeof(struct data) , IPC_CREAT | PERM);

    if(memoire == -1){
        perror("ERREUR MEMOIRE.");
        exit(1);
    }

    struct data *shared = (struct data*) shmat(memoire , NULL , 0);

    int semaphore = semget(KEY_SEM , 1 , IPC_CREAT | PERM);

    if(semaphore == -1){
        perror("ERREUR SEMGET");
        exit(1);
    }

    union semun arg;
    arg.val = 1;
    semctl(semaphore , 0 , SETVAL , arg);

    shared->ticket_prochain = 1;
    shared->ticket_en_cours = 1;

    shmdt(shared);
}