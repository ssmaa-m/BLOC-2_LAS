#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "utils_v3.h"

#define KEY  897
#define PERM 0666
#define MAX  50

int main(int argc, char *argv[]) {

    if(argc != 3){
        printf("Il manque des arguments.\n");
        exit(0);
    }

    // CREATION MEMOIRE
    unsigned short int IdMemoire = sshmget(KEY, sizeof(unsigned short int), IPC_CREAT | PERM);
    unsigned short int* memoire  = sshmat(IdMemoire);

    *memoire = 0;

    // CREATION SEMAPHORE
    int IdSemaphore = sem_create(KEY, 1, IPC_CREAT | PERM, 1);

    int Child1 = sfork();

    if(Child1 == 0){
        // FILS 1
        int Fd1 = sopen(argv[1], O_RDONLY , PERM);

        while (1) {
            unsigned short int buffer[MAX];
            int Rsize = sread(Fd1, buffer, sizeof(buffer));

            if(Rsize == 0){
                break;
            }

            unsigned short int taille = Rsize / sizeof(unsigned short int);

            for(int i = 0; i < taille ; i++){
                // IMPAIRE
                if(buffer[i] % 2 != 0){
                    sem_down0(IdSemaphore);
                    *memoire += buffer[i];
                    sem_up0(IdSemaphore);
                }
            }
        }
        sclose(Fd1);
        exit(0);
    }

    int Child2 = sfork();

    if(Child2 == 0){
        // FILS 2
        int Fd2 = sopen(argv[2], O_RDONLY , PERM);

        while (1) {
            unsigned short int buffer[MAX];
            int Rsize = sread(Fd2, buffer, sizeof(buffer));

            if(Rsize == 0){
                break;
            }

            unsigned short int taille = Rsize / sizeof(unsigned short int);

            for(int i = 0; i < taille; i++){
                // IMPAIRE
                if(buffer[i] % 2 != 0){
                    sem_down0(IdSemaphore);
                    *memoire += buffer[i];
                    sem_up0(IdSemaphore);
                }
            }
        }
        sclose(Fd2);
        exit(0);
    }
    swaitpid(Child1, NULL, 0);
    swaitpid(Child2, NULL, 0);
    printf("Somme des nombres impairs des fichiers %s et %s = %d\n", argv[1], argv[2], *memoire);
    sem_delete(IdSemaphore);
    sshmdt(memoire);
    sshmdelete(IdMemoire);
    exit(0);
}
