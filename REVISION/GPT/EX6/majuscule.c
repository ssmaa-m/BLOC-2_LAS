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

#define KEY  545
#define PERM 0666
#define MAX  256


int main () {

    int IdMemoire   = sshmget(KEY, MAX, IPC_CREAT | PERM);
    char* memoire   = sshmat(IdMemoire);
    int IdSemaphore = sem_create(KEY, 1, IPC_CREAT | PERM, 0);

    int Child = sfork();

    if(Child == 0){
        // FILS
        sem_down0(IdSemaphore);

        char chaine[MAX];
        for (int i = 0; i < strlen(memoire); i++){
            chaine[i] = toupper(memoire[i]);
        }

        chaine[strlen(memoire)] = '\0';

        strcpy(memoire, chaine);
        exit(0);
    } else {
        // PERE

        char chaine[MAX];
        int Rsize = sread(0, chaine, MAX);
        chaine[Rsize - 1] = '\0'; 
        strcpy(memoire, chaine);

        sem_up0(IdSemaphore);
        swaitpid(Child, NULL, 0);

        printf("RESULTAT : %s\n" , memoire);
    }
    sem_delete(IdSemaphore);
    sshmdt(memoire);
    sshmdelete(IdMemoire);
    exit(0);
}