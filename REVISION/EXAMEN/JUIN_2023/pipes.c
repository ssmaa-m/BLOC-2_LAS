#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "utils_v2.h"

#define MAX 80

int main(int argc, char **argv) {

    if(argc != 1){
        printf("Il ne faut aucun argument.\n");
        exit(0);
    }

    int fd1[2];
    spipe(fd1);
    int fd2[2];
    spipe(fd2);

    int nombreLigne = 0;

    int Child = sfork();

    if(Child == 0){
        // FILS 
        sclose(fd1[1]);
        sclose(fd2[0]);

        dup2(fd1[0], 0);
        dup2(fd2[1], 1);

        while (1) {
            char ligne[MAX];
            int Rsize = sread(0, ligne, MAX);

            if(Rsize == 0) {
                sclose(fd2[1]);
                break;
            }

            ligne[Rsize] = '\0';

            int taille = strlen(ligne);

            swrite(1, &taille, sizeof(int));

        }
        sclose(fd1[0]);
        exit(0);

    } else {
        // PERE 
        sclose(fd1[0]);
        sclose(fd2[1]);
        
        while (1) {
            char buffer[MAX];
            int Rsize = sread(0, buffer, MAX);

            if(Rsize == 0){
                sclose(fd1[1]);
                break;
            }

            buffer[Rsize - 1] = '\0';
            
            int size = swrite(fd1[1], buffer, strlen(buffer));

            if(size == 0){
                break;
            }

            int taille;
            sread(fd2[0], &taille, sizeof(int));
            
            printf("%s : %d\n", buffer, taille);
            nombreLigne++;
        }
        printf("Le programme a traité %d lignes.\n", nombreLigne);
        sclose(fd2[0]);
    }
}