#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

#include "utils.h"

int main () {

    int fd1[2];
    pipe(fd1);
    int fd2[2];
    pipe(fd2);

    int Pid = sfork();

    int X;
    int somme   = 0;
    int moyenne = 0;
    int taille  = 0;

    if(Pid == 0){
        // FILS
        close(fd1[1]);
        close(fd2[0]);

        while (1) {
           int size = sread(fd1[0], &X, sizeof(X));

            if(size == 0){
                break;
            }

            somme = somme + X;
            taille++;
            swrite(fd2[1], &somme, sizeof(somme));
        }
        moyenne = somme /taille;
        swrite(fd2[1], &moyenne, sizeof(moyenne));


        close(fd1[0]);
        close(fd2[1]);

    } else {
        // PERE
        close(fd1[0]);
        close(fd2[1]);

        printf("Entrez des entiers :\n");


        while (scanf("%d" , &X) != EOF){
            int Wsize = swrite(fd1[1], &X, sizeof(X));

            if(Wsize == 0){
                close(fd1[1]);
                break;
            }

            int Rsize = sread(fd2[0], &somme, sizeof(somme));

            if(Rsize == 0){
                break;
            }

            printf("Somme : %d\n", somme);
        }

        close(fd1[1]);
        
        sread(fd2[0], &moyenne, sizeof(moyenne));
        printf("Moyenne : %d\n", moyenne);

        close(fd2[0]);
    }
}