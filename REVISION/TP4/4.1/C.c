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

// VARIABLE GLOBAL
int nombreRecu    = 0;
int nombreEnvoyer = 0;
int fin           = 0;

// PERMET DE DETERMINER LE COMPORTEMENT QUAND LE SIGNAL ARRIVE
void handler1 (int signal) {
    swrite(1, "SIGNAL SIGUSR1 RECU !\n", sizeof("SIGNAL SIGUSR1 RECU !"));

    nombreRecu++;

    if(nombreRecu == 7){
        swrite(1, "FIN DU FILS. J'AI UTILISE MES 7 VIES..\n", sizeof("FIN DU FILS. J'AI UTILISE MES 7 VIES..\n"));
        exit(0);
    }

}

void handler2 (int signal) {
    fin = 1;
}

int main () {

    // LE SIGNAL DOIT ETRE ARME AVANT LE FORK
    ssigaction(SIGUSR1, handler1);
    ssigaction(SIGCHLD, handler2);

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
        while (fin != 1) {
            skill(Pid, SIGUSR1);
            nombreEnvoyer++;
        }

        printf("FIN DU PERE. %d SIGUSR1 ENVOYES.\n", nombreEnvoyer);
        exit(0);
    }
}