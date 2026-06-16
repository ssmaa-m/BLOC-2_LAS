#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 10

int main () {

    while (1) { 
        char buffer[BUFFER_SIZE];
        printf("Ecrivez une chaine de maximum 9 caractere.\n");
        int fd_read = read(0, buffer, 10);

        if(fd_read < 0){
            perror("Error read.\n");
            exit(0);
        }

        if(fd_read == 0){
            printf("Fin du programme.\n");
            break;
        }

        if(fd_read == BUFFER_SIZE && buffer[BUFFER_SIZE -1] != '\n'){
            printf("Chaine trop longue.\n");
            char c;
            while(read(0, &c, 1) > 0 && c != '\n');
            continue;
        }

        int fd_write = write(1, buffer , fd_read);

        if(fd_write < 0){
            perror("Error write.\n");
            exit(0);
        }
    }
}