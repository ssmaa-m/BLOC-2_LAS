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


#include "utils.h"

#define KEY  369
#define PERM 0666

struct ECRAN {
    int LastCreate;
    int LastCall;
};

int main () {

    // ON RECUPERE LA MEMOIRE PARTAGER 
    int IdMemoire          = sshmget(KEY, sizeof(struct ECRAN), 0);
    struct ECRAN *memoire  = sshmat(IdMemoire);
    
    // ON RECUPERE LE SEMAPHORE
    int IdSemaphore    = semget(KEY, 1, 0);

    sem_down(IdSemaphore ,0);

    if (memoire->LastCall < memoire->LastCreate){

        int ticketCall = ++(memoire->LastCall);
        printf("TICKET NUMERO %d VEUILLEZ VOUS PRESENTER AU GUICHET.\n" , ticketCall);

    } else {
        printf("IL N'Y A PLUS PERSONNE !");
    }
    sem_up(IdSemaphore ,0);
    sshmdt(memoire);
}