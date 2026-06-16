#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>


#define MAX_CARACTERE 10


int main () {

    char BUFFER[MAX_CARACTERE];

    while (1) {

        printf("Entrez une chaine de caractere de maximum 9 caractere.\n");

        int nbCharRd = read (0 , BUFFER , MAX_CARACTERE);

        if(nbCharRd == -1) {
            perror("Erreur read");
            exit(1);
        }

        if(nbCharRd == 0) {
            break;
        }

        if(nbCharRd == MAX_CARACTERE && BUFFER[nbCharRd - 1] != '\n'){
            fprintf(stderr, "Chaine trop longue.\n");
        }

        int nbCharWr = write(1 , BUFFER , nbCharRd);

        if(nbCharWr == -1) {
            perror("Erreur write");
            exit(1);
        }
    }
}