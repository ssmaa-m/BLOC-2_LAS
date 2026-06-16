#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>

#include "utils.h"

#define KEY  371
#define PERM 0666

struct Memoire {
    pid_t Pid_AIGUILLAGE;
    pid_t Pid_TRAIN;
};

void Handler (int signal) {
    // RIEN A FAIRE
}

int main (int argc , char* argv[]) {

    if(argc != 2 || (strcmp(argv[1], "L") != 0 && strcmp(argv[1], "R") != 0)){
        printf("Vous n'avez pas mis les bon arguments.\n");
        exit(1);
    }

    ssigaction(SIGUSR1,Handler);

    int IdMemoire = sshmget(KEY, sizeof(struct Memoire), 0);
    struct Memoire *memoire = sshmat(IdMemoire);

    int IdSemaphore = semget(KEY,1,0);

    printf("[%s] WAIT UNTIL THE SWITCH IS FREE\n" , getTime());
    sem_down(IdSemaphore, 0);

    memoire->Pid_TRAIN = getpid();

    if(strcmp(argv[1], "L") == 0){

        // GAUCHE
        kill(memoire->Pid_AIGUILLAGE, SIGUSR1);

        printf("[%s] WAIT UNTIL THE SWITCH IS ON THE CORRECT SIDE\n" , getTime());

        pause();

        printf("[%s] START CROSSING THE SWITCH\n" , getTime());
        sleep(10);

        printf("[%s] END CROSSING THE SWITCH\n", getTime());
    }

    if(strcmp(argv[1], "R") == 0){

        // DROITE
        kill(memoire->Pid_AIGUILLAGE, SIGUSR2);

        printf("[%s] WAIT UNTIL THE SWITCH IS ON THE CORRECT SIDE\n" , getTime());

        pause();

        printf("[%s] START CROSSING THE SWITCH\n" , getTime());
        sleep(10);

        printf("[%s] END CROSSING THE SWITCH\n", getTime());
    }
    
    sem_up(IdSemaphore, 0);
    sshmdt(memoire);
}