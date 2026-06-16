#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <signal.h>
#include <stdbool.h>
#include <unistd.h>

#include "utils.h"

#define KEY  371
#define PERM 0666

// VARIABLE GLOBAL
struct Memoire *memoire;

struct Memoire {
    pid_t Pid_AIGUILLAGE;
    pid_t Pid_TRAIN;
};

// VARIABLE GLOBAL
char actuelle;

void Gauche (int signal) {
    printf("[%s] A TRAIN WANTS TO GO LEFT\n", getTime());

    if(actuelle != 'L'){
        printf("[%s] MODIFYING SWITCH SIDE\n", getTime());
        sleep(5);
        actuelle = 'L';
    }

    printf("[%s] SWITCH OK\n", getTime());

    kill(memoire->Pid_TRAIN, SIGUSR1);
}

void Droite (int signal) {
    printf("[%s] A TRAIN WANTS TO GO RIGHT\n", getTime());

    if(actuelle != 'R'){
        printf("[%s] MODIFYING SWITCH SIDE\n", getTime());
        sleep(5);
        actuelle = 'R';
    }

    printf("[%s] SWITCH OK\n", getTime());
    kill(memoire->Pid_TRAIN, SIGUSR1);
}

// QUAND IL FAIT CTRL-C
void Fin (int signal) {
    printf("[%s] SWITCH DOWN\n", getTime());
    sshmdt(memoire);
    exit(0);
}

int main () {

    ssigaction(SIGUSR1, Gauche);
    ssigaction(SIGUSR2, Droite);
    ssigaction(SIGINT,  Fin);

    int IdMemoire = sshmget(KEY, sizeof(struct Memoire), 0);
    memoire = sshmat(IdMemoire);

    memoire->Pid_AIGUILLAGE = getpid();

    actuelle = 'L';

    while (1) {
        pause();
    }
}