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


#include "utils.h"

#define KEY 369
#define PERM 0666

int main () {

    int identificateur = semget (KEY, 1, IPC_CREAT | PERM);
    semctl(identificateur, 0,  SETVAL, 1);

    int Child1 = sfork();

    if(Child1 == 0){
        // FILS 1

        sem_down(identificateur, 0);

        for (int i = 0; i < 3; i++){
            sleep(1);
            printf("JE SUIS LE FILS %d\n" , getpid());
        }

        sem_up(identificateur, 0);
        exit(0);
    }

    int Child2 = sfork();

    if(Child2 == 0){
        // FILS 2

        sem_down(identificateur, 0);

        for (int i = 0; i < 3; i++){
            sleep(1);
            printf("JE SUIS LE FILS %d\n" , getpid());
        }

        sem_up(identificateur, 0);
        exit(0);
    }

    // IL ATTEND QUE C'EST ENFANTS ONT FINI !!
    wait(NULL);
    wait(NULL);
}