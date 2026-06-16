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

    // INCREMENTE DANS LA MEMOIRE ET PUIS MET LA VALEUR DANS PROCHAIN TICKET
    int prochainTicket = ++(memoire->LastCreate);

    printf("PROCHAINE TICKET : %d.\n" , prochainTicket);

    sem_up(IdSemaphore ,0);
    sshmdt(memoire);
}