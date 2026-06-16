#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "utils.h"

#define BUFFER_SIZE 81

int main (int argc, char *argv[]) {

    if(argc != 3){
        fprintf(stderr, "Usage: lireEtEcrire fichier1 fichier2\n");
        exit(1);
    }

    char* fichier1 = argv[1];
    char* fichier2 = argv[2];

    int fd1 = sopen(fichier1, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    int fd2 = sopen(fichier2, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    while(1){

        char buffer[BUFFER_SIZE];
        int read_size = sread(0, buffer, BUFFER_SIZE);

        if(read_size == BUFFER_SIZE && buffer[BUFFER_SIZE - 1] != '\n'){
            perror("Ligne trop longue.\n");

            char c;
            while(read(0, &c, 1) > 0 && c != '\n');
            continue;
        }

        // MAJUSCULE
        if(buffer[0] >= 65 && buffer[0] <= 90){
            swrite(fd1, buffer, read_size);

        }else if(buffer[0] >= 97 && buffer[0] <= 122){
            swrite(fd2, buffer, read_size);
        }else {
            continue;
        }
    }
    sclose(fd1);
    sclose(fd2);
}