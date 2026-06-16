#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#include "utils.h"

#define KEY 369

int main () {

    int identificateur = sshmget(KEY, sizeof(int), 0);

    int *memoire = sshmat (identificateur);

    for(int i = 0; i < 12; i++){
        sleep(5);

        printf("VALEUR DE L'ENTIER : %d\n" , *memoire);
    }

    sshmdt(memoire);
    sshmdelete(identificateur);
}