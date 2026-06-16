#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

#include "utils.h"

int main () {

    // CREATION DU PIPE
    int fd[2];
    spipe(fd);

    int Child_1 = sfork();

    if (Child_1 == 0) {
        // FILS 1
        close(fd[0]);

        sdup2(fd[1], STDOUT_FILENO);

        sexecl("/bin/ls", "ls", NULL);
    }

    int Child_2 = sfork();

    if(Child_2 == 0){
        // FILS 2
        close(fd[1]);

        sdup2(fd[0], STDIN_FILENO);

        sexecl("/bin/wc", "wc", "-l", NULL);
    }

    sclose(fd[0]);
    sclose(fd[1]);
    swaitpid(Child_1, NULL, 0);
    swaitpid(Child_2, NULL, 0);
}