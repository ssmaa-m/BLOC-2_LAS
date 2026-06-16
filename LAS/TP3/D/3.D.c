#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ctype.h>
#include <fcntl.h>
#include "utils.h"


int main () {

    int fd[2];

    if(pipe(fd) == -1){
        perror("Erreur pipe.");
        exit(1);
    }

    int pidChild1 = sfork();
    if(pidChild1 == 0){
        // FILS 1

        dup2(fd[1] , STDOUT_FILENO);

        sclose(fd[0]);
        sclose(fd[1]);

        execlp("ls" , "ls" , (char *) NULL);

        perror("execlp");
        exit(1);

    }else{
        // PERE
        int pidChild2 = sfork();

        if(pidChild2 == 0){
            //FILS 2

            dup2(fd[0] , STDIN_FILENO);
            sclose(fd[1]);
            sclose(fd[0]);

            char *args[] = {"grep" , ".c" , NULL};
            execvp("grep" , args);

            perror("execvp");
            exit(1);
        }

        sclose(fd[0]);
        sclose(fd[1]);
        swait(NULL);
        swait(NULL);
    }
}