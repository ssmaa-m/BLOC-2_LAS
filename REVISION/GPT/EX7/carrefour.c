#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/shm.h>
#include <sys/ipc.h>

#include "utils.h"

#define KEY  987
#define PERM 0666
#define MAX  15

// VARIABLE GLOBAL
int IdMemoire   = 0;
char* memoire   = NULL;
int IdSemaphore = 0;
int Child       = 0;

void handler (int signal) {
    kill(Child, SIGKILL);
    swaitpid(Child, NULL, 0);

    sem_delete(IdSemaphore);
    sshmdt(memoire);
    sshmdelete(IdMemoire);
    
    exit(0);
}

int main () {
    ssigaction(SIGINT, handler);

    // CREATION DE LA MEMOIRE
    IdMemoire = sshmget(KEY, MAX, IPC_CREAT | PERM);
    memoire = sshmat(IdMemoire);

    // CREATION DU SEMAPHORE
    IdSemaphore = sem_create(KEY, 1, IPC_CREAT | PERM, 0);

    Child = sfork();

    if(Child == 0){
        // FILS
        
        while (1) {
            sem_down0(IdSemaphore);
            if(strcmp(memoire,"ROUGE") == 0){
                printf("VOITURE : J'ATTEND.\n\n");
            } else if (strcmp(memoire, "VERT") == 0) {
                printf("VOITURE : JE PASSE.\n\n");
            }
        }

    } else {
        // PERE 
        while (1) {
            strcpy(memoire, "ROUGE");
            printf("FEU : ROUGE\n");
            sem_up0(IdSemaphore);
            sleep(3);
            strcpy(memoire, "VERT");
            printf("FEU : VERT\n");
            sem_up0(IdSemaphore);
            sleep(3);
        }
    }
}