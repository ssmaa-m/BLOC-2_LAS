#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "utils.h"


void handler(int signal){
   char* nom = strsignal(signal);
   write(1 , nom , strlen(nom));
   write(1, "\n" , 1);
}


int main () {

    for(int i = 1; i < 32; i++){
        if( signal(i , handler) == SIG_ERR){
            write(1 , "Erreur signal !\n" , sizeof("Erreur signal !\n") - 1);
        }
    }

    while(1){
        write(1 , "." , 1);
        sleep(1);
    }

}