#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define TAILLE_MAX 81

int main (int argc , char *argv[]) {

    if(argc != 3){
        char msg[] = "Usage : lireEtEcrire fichier1 fichier2\n";
        write(2 , msg , strlen(msg));
        exit(1);
    }

    int fd1 = open(argv[1] , O_WRONLY | O_CREAT | O_TRUNC , 0644 );
    int fd2 = open(argv[2] , O_WRONLY | O_CREAT | O_TRUNC , 0644 );

    if(fd1 == -1 || fd2 == -1){
        perror("Erreur open");
        exit(1);
    }

    char ligne[TAILLE_MAX];
    int index = 0;
    char c;

    while (1) {

        int r = read(0 , &c , 1);

        if(r == -1){
            perror("Erreur read");
            exit(1);
        }

        if(r == 0){
            break;
        }

        if(c == '\n'){

            if(index > 80){
                char msg[] = "La ligne est trop longue.\n";
                write(2 , msg , strlen(msg));
            }
            else if(index > 0){

                ligne[index] = '\n';

                if('A' <= ligne[0] && ligne[0] <= 'Z'){
                    write(fd1 , ligne , index + 1);
                }
                else if('a' <= ligne[0] && ligne[0] <= 'z'){
                    write(fd2 , ligne , index + 1);
                }
            }

            index = 0; // nouvelle ligne
        }
        else{
            if(index < 80){
                ligne[index] = c;
            }
            index++;
        }
    }

    close(fd1);
    close(fd2);

    return 0;
}