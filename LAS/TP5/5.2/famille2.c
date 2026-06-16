#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/sem.h>

#include "utils.h"

#define KEY  369
#define PERM 0666


int main () {

    int semid = semget(KEY , 1 , IPC_CREAT | PERM);
    semctl(semid , 0 , SETVAL , 1);

    int pidChild_1 = sfork();

    if(pidChild_1 == 0){
        // FILS
        struct sembuf DOWN = {0 , -1 , 0};
        struct sembuf UP   = {0 ,  1 , 0};

        semop(semid, &DOWN, 1);

        for(int i = 0; i < 3; i++){
            printf("Je suis le fils %d\n" , getpid());
            sleep(1);
        }

        semop(semid , &UP , 1);
        return 0;
    }

    int pidChild_2 = sfork();

    if(pidChild_2 == 0){
        // FILS
        struct sembuf DOWN = {0 , -1 , 0};
        struct sembuf UP   = {0 ,  1 , 0};

        semop(semid, &DOWN, 1);

        for(int i = 0; i < 3; i++){
            printf("Je suis le fils %d\n" , getpid());
            sleep(1);
        }

        semop(semid, &UP , 1);
        return 0;
    }

    swait(NULL);
    swait(NULL);
}