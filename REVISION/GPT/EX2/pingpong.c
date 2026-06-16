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


    int fd1[2];
    int fd2[2];
    
    spipe(fd1);
    spipe(fd2);

    int PidChild = sfork();

    if(PidChild == 0){
        // FILS
        sclose(fd1[1]);
        sclose(fd2[0]);

        while (1) {
            
            char buffer[MAX];
            int Rsize = sread(fd1[0], buffer, MAX);

            if(Rsize == 0){
                break;
            }

            buffer[Rsize] = '\0';

            for (int i = 0; i < Rsize; i++){
                buffer[i] = toupper(buffer[i]);
            }

            swrite(fd2[1], buffer, strlen(buffer));
        }

        sclose(fd1[0]);
        sclose(fd2[1]);
    } else {
        // PERE
        sclose(fd1[0]);
        sclose(fd2[1]);

        while (1) {

            char buffer[MAX];
            int Rsize = sread(0, buffer, MAX);

            if(Rsize == 0){
                break;
            }

            buffer[Rsize - 1] = '\0';
            
            swrite(fd1[1], buffer, strlen(buffer));

            char chaine[MAX];
            int size = sread(fd2[0], chaine, MAX);

            chaine[size] = '\0';

            printf("REPONSE : %s\n", chaine);
        }

        sclose(fd1[1]);
        sclose(fd2[0]);
        swaitpid(PidChild, NULL, 0);
    }
}