#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "utils.h"

void handler(int signal) {
    write(1 , "SIGNAL SIGUSR1 RECU !\n" , sizeof("SIGNAL SIGUSR1 RECU !\n") - 1);
    _exit(0);
}

int main () {

    signal(SIGUSR1,handler);

    int pidChild = sfork();

    if(pidChild == 0){
        // FILS 
        while(1) {
            pause();
        }
    } else {
        // PERE
        sleep(1);
        kill(pidChild , SIGUSR1);
    }

}