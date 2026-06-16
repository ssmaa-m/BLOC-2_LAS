#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>


#include "utils.h"
#include "inscriptionRequest.h"


// ICI ON SAIT DEJA QUE C'EST LE FILS
void fils (void* Fd1, void* Fd2) {

    // ON CASTE CAR FD1 et FD2 SONT DES ENTIERS !
    int *fd1 = (int *) Fd1;
    int *fd2 = (int *) Fd2;

    close(fd1[1]);
    close(fd2[0]);

    int saveStdout = dup(1);
    dup2(fd2[1] , 1);
    close(fd2[1]);

    InscriptionRequest IR;
    int reponseOK  = 1;
    int reponseKO  = 0;

    while (1) {
            
        int SizeR = sread(fd1[0], &IR, sizeof(IR));

        if(SizeR != 0){
                
            if(IR.nbYearPastInEducation < 3){
                    swrite(1, &reponseOK, sizeof(reponseOK));
            } else {
                    swrite(1, &reponseKO, sizeof(reponseKO));
            }

        } else {
            close(1);
            dup2(saveStdout, 1);
            close(saveStdout);
            printf("Moi, le fils, j’ai fini mon boulot\n");
            break;
        }
    }

    close(fd1[0]);
}

void pere (void* Fd1, void* Fd2){
    int *fd1 = (int *) Fd1;
    int *fd2 = (int *) Fd2;

    close(fd1[0]);
    close(fd2[1]);

    InscriptionRequest IR;
    int nombreOK   = 0;
    int compteur   = 0;
    int reponseRETURN;

    // LIS LES IR DEPUIS STDIN (0) 
    while (1) {
         
        int Rsize = sread(0, &IR , sizeof(IR));

        if(Rsize != 0) {

            if(compteur % 2 == 0){
                // PERE
                printf("Traiter par le père : %s %d\n", IR.name, IR.nbYearPastInEducation);
                nombreOK++;

            } else {
                // FILS
                swrite(fd1[1], &IR, sizeof(IR));

                printf("En attente traiter par le fils : %s %d\n", IR.name, IR.nbYearPastInEducation);

                sread(fd2[0] , &reponseRETURN, sizeof(reponseRETURN));

                if (reponseRETURN == 1){
                    nombreOK++;
                }
            }
            compteur++;
        } else {
            break;
        }
    }

    printf("Nombre total d'inscriptions acceptées : %d\n", nombreOK);
    close(fd1[1]);


    int Rsize = sread(fd2[0], &reponseRETURN, sizeof(reponseRETURN));

    if(Rsize == 0){
        printf("OK, mon fils n’a plus rien à me transmettre\n");
    }

    wait(NULL);
    close(fd2[0]);
}

int main () {

    int fd1[2];
    pipe(fd1);
    int fd2[2];
    pipe(fd2);

    fork_and_run2(fils, fd1, fd2);
    pere(fd1, fd2);
}