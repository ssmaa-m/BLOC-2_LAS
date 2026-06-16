#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "utils.h"

int main () {

    int pid = sfork();

    if(pid == 0){
        // FILS 
        printf("4 5 6\n");
        exit(5);

    }else {
        // PERE 
        int status;
        swaitpid(pid, &status, 0);

        printf("1 2 3\n");

        if(WIFEXITED(status)){
            int exit_code = WEXITSTATUS(status);
            printf("Exit code : %d\n" , exit_code);
        }

    }
}