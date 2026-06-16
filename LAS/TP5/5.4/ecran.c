#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#include "utils.h"

#define KEY  369
#define KEY_SEM 1234
#define PERM 0666

struct data {
    int ticket_prochain;
    int ticket_en_cours;
};

void DOWN(int semid);
void UP(int semid);


int main () {

    int memoire = shmget(KEY , sizeof(struct data) , 0);

    if(memoire == -1){
        perror("ERREUR MEMOIRE.");
        exit(1);
    }

    struct data *shared = (struct data*) shmat(memoire , NULL , 0);

    int semaphore = semget(KEY_SEM , 1 , 0);

    DOWN(semaphore);

    if(shared->ticket_en_cours < shared->ticket_prochain){
        printf("Ticket %d\n", shared->ticket_en_cours);
        shared->ticket_en_cours++;
    }else{
        printf("Il n’y a plus personne.\n");
    }
    
    UP(semaphore);
    shmdt(shared);
}

void DOWN(int semid) {
    struct sembuf op = {0, -1, 0};
    semop(semid, &op, 1);
}

void UP(int semid) {
    struct sembuf op = {0, 1, 0};
    semop(semid, &op, 1);
}