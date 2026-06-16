#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ctype.h>
#include <fcntl.h>
#include "utils.h"


int main () {

    int fd1[2];

    if(pipe(fd1) == -1){
        perror("Erreur fd1");
        exit(1);
    }

    int fd2[2];
    if(pipe(fd2) == -1){
        perror("Erreur fd2");
        exit(1);
    }

    int pidChild = sfork();

    if(pidChild == 0){
        // FILS
        sclose(fd1[1]);
        sclose(fd2[0]);

        int n;
        int entier;
        int somme = 0;
        int count = 0;
        while((n = sread(fd1[0] , &entier , sizeof(int))) > 0){
            somme += entier;
            count++;
            swrite(fd2[1] , &somme , sizeof(int));
        }

        if(count > 0){
            float moyenne = (float)somme / count;
            swrite(fd2[1] , &moyenne , sizeof(float));
        }

        sclose(fd1[0]);
        sclose(fd2[1]);
        exit(0);

    } else {
        // PERE
        sclose(fd1[0]);
        sclose(fd2[1]);

        int entier;

        while(scanf("%d" , &entier) != EOF){
            swrite(fd1[1] , &entier , sizeof(int));

            int somme; 
            sread(fd2[0] , &somme , sizeof(int));
            printf("Somme cumulée : %d\n", somme);
        }

        sclose(fd1[1]);

        float moyenne;
        sread(fd2[0] , &moyenne , sizeof(float));
        printf("Moyenne finale : %.2f\n" , moyenne);

        sclose(fd2[0]);
        swait(NULL);
    }

}