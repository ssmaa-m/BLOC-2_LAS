#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "utils_v2.h"

#define TABSIZE 1000
#define KEY_SHM 324
#define KEY_SEM 865
#define PERM    0666

int pipefd[2];

void childHandler() {

}

int main(int argc, char *argv[]) {

    // CREATION DE LA MEMOIRE
    int IdMemoire = sshmget(KEY_SHM, TABSIZE, IPC_CREAT | PERM);
    int *memoire  = sshmat(IdMemoire);

    for(int i = 0; i < TABSIZE; i++){
        memoire[i] = 0;
    }

    // CREATION DU SEMAPHORE
    int IdSemaphore = sem_create(KEY_SEM, 1, IPC_CREAT | PERM, 1);

    spipe(pipefd);

    int nombreFils = atoi(argv[1]);

    for(int i = 0; i < nombreFils; i++){

        int PidChild = sfork();

        if(PidChild == 0){
            // FILS
            sclose(pipefd[1]);

            while (1) {
                int valeur;
                int Rsize = sread(pipefd[0], &valeur, sizeof(int));

                if(Rsize == 0){
                    break;
                }

                sem_down0(IdSemaphore);
                memoire[valeur]++;
                sem_up0(IdSemaphore);
            }
            sclose(pipefd[0]);
            exit(0);
        }
    }

    // PERE
    sclose(pipefd[0]);
    int tailleTableau = atoi(argv[2]);
    for(int i = 3; i < tailleTableau + 3; i++){
        int valeur = atoi(argv[i]);
        swrite(pipefd[1], &valeur, sizeof(int));
    }
    sclose(pipefd[1]);

    for(int i = 0; i < atoi(argv[1]); i++){
        swait(NULL);
    }

    for(int i = 0; i < TABSIZE; i++){
        if(memoire[i] != 0){
            sem_down0(IdSemaphore);
            for(int j = 0; j < memoire[i]; j++){
                printf("%d ", i);
            }
            sem_up0(IdSemaphore);
        }
    }
    sem_delete(IdSemaphore);
    sshmdt(memoire);
    sshmdelete(IdMemoire);
}