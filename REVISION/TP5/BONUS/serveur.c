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
#include <ctype.h>

#include "utils.h"

#define KEY  370
#define PERM 0666
#define MAX  11

int main () {

    int IdMemoire = sshmget(KEY, MAX, 0);
    char* memoire = sshmat(IdMemoire);

    int IdSemaphore = semget(KEY, 2, 0);

    sem_down(IdSemaphore, 0);

    for(int i = 0; i < strlen(memoire); i++){
        memoire[i] = toupper(memoire[i]);
    }

    sem_up(IdSemaphore, 1);

    shmdt(memoire);
}
