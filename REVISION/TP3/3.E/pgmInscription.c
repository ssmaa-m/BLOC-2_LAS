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

int main () {

    int fd1[2];
    pipe(fd1);
    int fd2[2];
    pipe(fd2);

    int Pid = sfork();

    InscriptionRequest IR;
    int nombreOK   = 0;
    int compteur   = 0;
    int reponseOK  = 1;
    int reponseKO  = 0;
    int reponseRETURN;

    if(Pid == 0){
        // FILS
        close(fd1[1]);
        close(fd2[0]);

        while (1) {
            
            int SizeR = sread(fd1[0], &IR, sizeof(IR));

            if(SizeR != 0){
                
                if(IR.nbYearPastInEducation < 3){
                    swrite(fd2[1], &reponseOK, sizeof(reponseOK));
                } else {
                    swrite(fd2[1], &reponseKO, sizeof(reponseKO));
                }

            } else {
                break;
            }
        }

        close(fd1[0]);
        close(fd2[1]);
    } else {
        // PERE
        close(fd1[0]);
        close(fd2[1]);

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
        wait(NULL);
        close(fd2[0]);
    }
}