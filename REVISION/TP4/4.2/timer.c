#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

#include "utils.h"

void handler (int signal) {
    char* nom = strsignal(signal);

    // POUR METTRE UNE VARIABLE DANS UN WRITE 
    char buffer[100];
    sprintf(buffer, "SIGNAL %s RECU", nom);

    swrite(1, buffer, strlen(buffer));
}

int main () {
    
    printf("HELLO , I AM TIMER (PID : %d)\n" , getpid());

    for (int i = 0; i < 32; i++){

        struct sigaction action;
        action.sa_handler = handler;

        int resultat = sigaction(i, &action, NULL);

        if(resultat == -1){
            char* nom = strsignal(i);
            printf("Signal %d (%s) non capture\n", i, nom);
        }

    }

    while (1) {
        int WSize = write(1, ".", 1);
        if(WSize == -1){
            perror("Error execution write.");
        }
        sleep(1);
    }

}