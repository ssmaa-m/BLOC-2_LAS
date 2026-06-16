#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ctype.h>
#include <fcntl.h>
#include "utils.h"

int main () {

    // CREATION D'UN TABLEAU POUR POUVOIR LIRE ET ECRIRE
    int fd[2];
    // REMPLIS LES DEUX CASES DU TABLEAU (fd[])

    if(pipe(fd) == -1){
        perror("Probleme avec le pipe");
        exit(1);
    }

    // CREATION DU PROCESSUS FILS
    int pid = sfork();

    if(pid == 0){
        // FILS
        sclose(fd[1]);
        char buffer[256];
        int n;

        while((n = sread(fd[0] , buffer , sizeof(buffer))) > 0){
            for(int i = 0; i < n ; i++){
                buffer[i] = toupper(buffer[i]);
            }
            swrite(STDOUT_FILENO , buffer , n);
        }
        sclose(fd[0]);
        exit(0);

    }else{
        // PERE
        sclose(fd[0]);

        int fdFile = open("input.txt" , O_RDONLY);

        if(fdFile == -1){
            perror("Erreur open");
            exit(1);
        }

        dup2(fdFile , STDIN_FILENO);
        close(fdFile);


        // Stocker
        char buffer[256];
        int n;

        while((n = sread(STDIN_FILENO, buffer, sizeof(buffer))) > 0){
            swrite(fd[1] , buffer , n);
        }
        sclose(fd[1]);
        swait(NULL);
    }
}