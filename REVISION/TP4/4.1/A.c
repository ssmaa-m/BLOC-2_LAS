#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>

#include "utils.h"

int main () {

    int Pid = sfork();

    if (Pid == 0){
        // FILS
        printf("PROCESSUS FILS : %d\n" , getpid());
        while (1) {
            sleep(1);
        }

    } else {
        // PERE

        printf("PROCESSUS PERE : %d\n" , getpid());
        exit(0);

    }
}