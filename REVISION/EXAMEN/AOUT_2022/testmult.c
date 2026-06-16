#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include "testmult.h"
#include "utils_v1.h"

/* Return a random number between 1 and 9 */
int alea()
{
    int c = randomIntBetween(1, 9);
    return c;
}

//TODO
int bonneReponse    = 0;
int MauvaiseReponse = 0;


void handler (int signal) {
    printf("Temps imparti écoulé.\n");
    exit(0);
}

int main(int argc, char **argv) {

    ssigaction(SIGALRM, handler);

    int fd1[2];
    spipe(fd1);
    int fd2[2];
    spipe(fd2);

    if(argc != 2){
        printf("Erreur arguments.\n");
        exit(0);
    }

    int temp = atoi(argv[1]);

    int Child = sfork();

    if(Child == 0){
        // FILS
        sclose(fd1[1]);
        sclose(fd2[0]);

        while (1) {
            struct mult multiplication;
            int Rsize = sread(fd1[0], &multiplication, sizeof(struct mult));

            if(Rsize == 0){
                break;
            }

            printf("%d * %d = ", multiplication.a , multiplication.b);
            fflush(stdout);

            alarm(temp);
            int reponse;
            scanf("%d", &reponse);

            swrite(fd2[1], &reponse, sizeof(int));
        }


        sclose(fd1[0]);
        sclose(fd2[1]);
    } else {
        // PERE
        sclose(fd1[0]);
        sclose(fd2[1]);

        for(int i = 0; i < NB_QUEST; i++){
            struct mult multiplication;
            multiplication.a = alea();
            multiplication.b = alea();

            int calcule = multiplication.a * multiplication.b;

            swrite(fd1[1], &multiplication, sizeof(struct mult));

            int reponse;
            sread(fd2[0], &reponse, sizeof(int));

            if(reponse == calcule){
                bonneReponse++;
            }else {
                MauvaiseReponse++;
            }
        }

        printf("Fils a obtenue %d bonne(s) reponse(s), %d mauvaise(s)\n", bonneReponse, MauvaiseReponse);
        printf("Temps imparti écoulé.\n");
        sclose(fd1[1]);
        sclose(fd2[0]);
    }

}
