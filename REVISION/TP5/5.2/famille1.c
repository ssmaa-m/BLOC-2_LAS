#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

#include "utils.h"

int main () {

    int Child1 = sfork();

    if(Child1 == 0){
        // FILS 1

        for (int i = 0; i < 3; i++){
            sleep(1);
            printf("JE SUIS LE FILS %d\n" , getpid());
        }

        exit(0);
    }

    int Child2 = sfork();

    if(Child2 == 0){
        // FILS 2

        for (int i = 0; i < 3; i++){
            sleep(1);
            printf("JE SUIS LE FILS %d\n" , getpid());
        }

        exit(0);
    }

    // IL ATTEND QUE C'EST ENFANTS ONT FINI !!
    wait(NULL);
    wait(NULL);
}