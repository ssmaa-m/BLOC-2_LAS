#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "utils.h"

#define MAX_CARACTERE 20

int main () {

    // a
    printf("Entrez le nom du script :\n");
    char ligne[21];
    int taille = sread(0 , ligne , MAX_CARACTERE);
    ligne[taille] = '\0';

    // b
    int fd = sopen(ligne , O_WRONLY | O_CREAT | O_TRUNC , 0700);
    close(fd);

    // c
    int childId = sfork();

    if(childId == 0){
        exec("/bin/ls", "ls", "-l" , ligne, NULL),
        perror("exec");
        exit(1);
    }
}