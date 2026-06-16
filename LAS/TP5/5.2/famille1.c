#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#include "utils.h"

#define KEY  369
#define PERM 0666

int main () {

    int pidChild_1 = sfork();

    if(pidChild_1 == 0){
        // FILS
        for(int i = 0; i < 3; i++){
            printf("Je suis le fils %d\n" , getpid());
            sleep(1);
        }
        return 0;
    }

    int pidChild_2 = sfork();

    if(pidChild_2 == 0){
        // FILS
        for(int i = 0; i < 3; i++){
            printf("Je suis le fils %d\n" , getpid());
            sleep(1);
        }
        return 0;
    }

    swait(NULL);
    swait(NULL);
}