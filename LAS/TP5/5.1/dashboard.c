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
        perror("Error shmget");
    }

    int *shared = (int *) shmat(memoire , NULL , 0);

    sleep(1);

    for(int i = 0; i < 60; i += 5){
        printf("%d\n" , *shared);
        sleep(5);
    }

    shmdt(shared);

}