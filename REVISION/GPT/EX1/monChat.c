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

#define MAX 256

int main () {

    // CREATION DU PIPE
    int fd[2];
    spipe(fd);

    int PidChild = sfork();

    if (PidChild == 0){
        // FILS
        sclose(fd[1]);

        while (1) {
            char buffer[MAX];
            int Rsize = sread(fd[0], buffer, MAX);

            if(Rsize == 0){
                printf("FIN FILS.\n");
                break;
            }

            buffer[Rsize] = '\0';

            for (int i = 0; i < Rsize; i++){
                buffer[i] = toupper(buffer[i]);
            }

            printf("%s\n", buffer);
        }
        sclose(fd[0]);
    } else {
        // PERE
        sclose(fd[0]);

        while (1) {

            char buffer[MAX];
            int Rsize = sread(0, buffer, MAX);

            if(Rsize == 0){
                break;
            }

            swrite(fd[1], buffer, (Rsize - 1));
        }
        sclose(fd[1]);
        swaitpid(PidChild, NULL, 0);
    }
}