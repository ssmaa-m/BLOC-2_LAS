#include <sys/types.h>
#include <sys/stat.h>
#include<sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include "utils.h"


int main () {

    int fd[2];
    spipe(fd);

    int Pid = sfork();

    
    char buffer[200];
    if(Pid == 0){
        // FILS
        close(fd[1]);

        while (1) {
            
            int Rsize = sread(fd[0] , buffer, sizeof(buffer));

            if(Rsize == 0){
                break;
            }

            for(int i = 0; i < Rsize; i++){
                char c = toupper(buffer[i]);
                swrite(1, &c, 1);
            }
        }

        close(fd[0]);
    } else {
        // PERE
        close(fd[0]);

        int fichier = sopen("texte.txt" , O_RDONLY, 0777);
        dup2(fichier, 0);
        close(fichier);

        while (1) {
            int Rsize = sread(0, buffer, sizeof(buffer));

            if(Rsize == 0){
                break;
            }

            swrite(fd[1], buffer, Rsize);
        }

        close(fd[1]);
        wait(NULL);
    }

}