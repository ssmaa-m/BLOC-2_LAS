#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include "utils.h"

int main (int argc, char* argv[]) {

    int fd[2];
    pipe(fd);

    int Pid1 = sfork();

    if(Pid1 == 0){
        // FILS 1
        close(fd[0]);

        dup2(fd[1] , 1);
        close(fd[1]);


        execlp(argv[1], argv[1], NULL);

        // Si execlp reussis ca ne sera jamais executé , or si il echoue on envoie une erreur
        perror("Error execlp");
        exit(0);
    }

    int Pid2 = sfork();

    if(Pid2 == 0){
        // FILS 2
        close(fd[1]);

        dup2(fd[0] , 0);
        close(fd[0]);

        // Creation d'un tableau
        char* args[] = {argv[2], argv[3], NULL};
        execvp(argv[2], args);

        perror("Error execvp");
        exit(0);
    } else {
        close(fd[0]);
        close(fd[1]);
        wait(NULL);
        wait(NULL);
    }

}