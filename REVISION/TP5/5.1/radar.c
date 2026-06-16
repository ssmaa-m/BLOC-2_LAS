#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#include "utils.h"

#define KEY  369
#define PERM 0666
#define MIN  0
#define MAX  10
int main () {

    int identificateur = sshmget(KEY, sizeof(int), IPC_CREAT | PERM);

    int *memoire = sshmat (identificateur);

    for (int i = 0; i < 20; i++){

        // QUEL EST LE MIN ET MAX ICI ?
        *memoire = randomIntBetween(MIN, MAX);

        sleep(3);

    }
    sshmdt(memoire);
}