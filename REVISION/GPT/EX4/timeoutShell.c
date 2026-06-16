#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

#include "utils.h"

#define MAX 256

int main () {
    
    printf("VEUILLEZ ENTRER UNE COMMANDE.\n");
    char commande[MAX];
    int size = sread(0, commande, MAX);

    commande[size - 1] = '\0';

    int Pid = sfork();

    if(Pid == 0){
        // FILS
        char* chemin[] = {commande, NULL};
        execvp(commande, chemin);
        exit(1);

    }

    sleep(5);

    int vivant = waitpid(Pid, NULL, WNOHANG);

    if(vivant == 0){
        skill(Pid, SIGKILL);
    }
    swaitpid(Pid, NULL, 0);
}