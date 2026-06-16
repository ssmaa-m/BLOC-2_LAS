#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "utils.h"

#define NUMBER_OF_ITERATIONS 10000000
#define FILENAME_FWRITE "fwrite.bin"

int main () {

    FILE *fout = fopen(FILENAME_FWRITE, "wb");
    
    if(fout == NULL){
        perror("Erreur : ouverture du fichier\n");
        exit(10);
    }

    for(int i = 0; i < NUMBER_OF_ITERATIONS; i++){
        if(fwrite(&i, sizeof(int), 1, fout) != 1){
            perror("Erreur : ecriture dans fichier\n");
            exit(20);
        }
    }

    if(fclose(fout)){
        perror("Erreur : fermeture du fichier ouvert en écriture\n");
        exit(13);
    }
}