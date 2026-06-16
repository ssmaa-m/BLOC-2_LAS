#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#include "utils.h"

#define KEY  369
#define PERM 0666


int main () {
    
    int memoire = shmget(KEY , sizeof(int) , IPC_CREAT | PERM);

    if(memoire == -1){
        perror("Erreur shmget");
    }

    int *shared = (int *) shmat(memoire , NULL , 0);


    for(int i = 0; i < 60; i += 3){
        *shared = randomIntBetween(1 , 10);
        sleep(3);
    }

    shmdt(shared);

}