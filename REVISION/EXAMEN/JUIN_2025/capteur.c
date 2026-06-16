#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#include "utils_v3.h"

// VARIABLE GLOBAL
int NOW  = 0;
int fd[2];
volatile sig_atomic_t fin = 0;

// RECUPERER LA MESURE DEMANDER PAR LE CONTROLEUR
void mesure (int signal) {
    NOW += 2;
}

void end (int signal) {
    fin = 1;
}

int main() {
    ssigaction(SIGINT, end);

    spipe(fd);

    int Child = sfork();

    if(Child == 0){
        // FILS (CAPTEUR)
        sclose(fd[0]);
        ssigaction(SIGUSR1, mesure);
        ssigaction(SIGINT, end);

        while (1) {
            pause();
            if(fin == 1){
                break;
            }
            swrite(fd[1], &NOW, sizeof(int));
        }
        sclose(fd[1]);
        printf("[Capteur] Fermeture\n");
        exit(0);
    } else {
        // PERE (CONTROLEUR)
        sclose(fd[1]);
        while (1) {
            if(fin == 1){
                skill(Child, SIGINT);
                break;
            }
            sleep(1);
            skill(Child, SIGUSR1);
            int valeur;
            sread(fd[0], &valeur, sizeof(int));
            printf("[Controleur] Mesure reçue : température = %d°C\n", valeur);
        }
        sclose(fd[0]);
    }
    swaitpid(Child, NULL, 0);
    printf("[Controleur] Fin des mesures\n");
    exit(0);
}
