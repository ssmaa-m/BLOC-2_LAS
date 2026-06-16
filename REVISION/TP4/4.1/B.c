#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <signal.h>

#include "utils.h"


// PERMET DE DETERMINER LE COMPORTEMENT QUAND LE SIGNAL ARRIVE
void handler (int signal){
    swrite(1, "SIGNAL SIGUSR1 RECU !\n", sizeof("SIGNAL SIGUSR1 RECU !"));
    exit(0);
}

int main () {

    // LE SIGNAL DOIT ETRE ARME AVANT LE FORK
    ssigaction(SIGUSR1, handler);

    int Pid = sfork();

    if (Pid == 0){
        // FILS
        printf("PROCESSUS FILS : %d\n" , getpid());

        while (1) {
            sleep(1);
        }

    } else {
        // PERE

        printf("PROCESSUS PERE : %d\n" , getpid());

        // PERMET D'ATTENDRE QUE LE FILS DEMARE AVANT D'ENVOYER LE SIGNAL
        sleep(1);

        // ENVOYER LE SIGNAL AU FILS
        skill(Pid, SIGUSR1);

        exit(0);

    }
}