#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "utils.h"

volatile sig_atomic_t nbSignal = 0;
volatile sig_atomic_t count    = 0;
volatile sig_atomic_t end      = 0; 

void handler(int signal) {
    if(nbSignal < 7){
        nbSignal++;
        write(1 , "SIGNAL SIGUSR1 RECU !\n" , sizeof("SIGNAL SIGUSR1 RECU !\n") - 1);
    }
    
    if(nbSignal == 7){
        write(1, "Fin du fils. J'ai utilisé mes 7 vies..\n" , sizeof("Fin du fils. J'ai utilisé mes 7 vies..\n") - 1);
        _exit(0);
    }
}

void handlerChild (int signal){
    end = 1;
}

int main () {

    signal(SIGUSR1,handler);
    signal(SIGCHLD,handlerChild);

    int pidChild = sfork();

    if(pidChild == 0){
        // FILS 
        while(nbSignal < 7) {
            pause();
        }
    } else {
        // PERE
        while(end != 1){
         kill(pidChild , SIGUSR1);
         count++;
        }
        printf("Fin du père. %d SIGUSR1 envoyés.\n", count);
    }

}