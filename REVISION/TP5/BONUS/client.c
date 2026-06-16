#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <string.h>

#include "utils.h"

#define KEY  370
#define PERM 0666
#define MAX  11

int main (int argc , char* argv[]) {

    if(argc != 2){
        printf("Erreur Arguments");
        exit(1);
    }

    int IdMemoire = sshmget(KEY, MAX, 0);
    char* memoire = sshmat(IdMemoire);

    int IdSemaphore = semget(KEY, 2, 0);

    // LE CLIENT ECRIT DEDANS , LA MEMOIRE EST PRETE
    strcpy(memoire , argv[1]);

    // LE SERVEUR PEUT SE REVEILLER MTN QUE LA MEMOIRE A UNE CHAINE
    sem_up  (IdSemaphore, 0);
    sem_down(IdSemaphore, 1);

    printf("%s\n", memoire);
    shmdt(memoire);
}