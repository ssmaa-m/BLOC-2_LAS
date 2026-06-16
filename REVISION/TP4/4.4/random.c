#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#include "utils.h"

/// Déclaration de constantes

#define MAX_VAL   1000000000   // 1 milliard
#define SEUIL     MAX_VAL/2
#define POURCENT  SEUIL/(double)MAX_VAL*100

// VARIABLE GLOBAL
int fd1[2];
int fd2[2];

bool FILS1 = false;
bool FILS2 = false;

int cmp1  = 0;
int nInf1 = 0;

int cmp2  = 0;
int nInf2 = 0;

int Pid1;
int Pid2;




void handler1 (int signal) {

    if(FILS1 || FILS2) {
        return;
    }

    close(fd1[0]);
    close(fd2[0]);

    close(fd1[1]);
    close(fd2[1]);

    wait(NULL);
    wait(NULL);

    swrite(1, "FIN DU PERE\n", strlen("FIN DU PERE\n"));

    exit(0);
}

void handler2 (int signal) {

    if (FILS1) {
        float pourcentage = nInf1 / (float) cmp1 * 100;
        char buffer[100];
        sprintf(buffer, "FILS 1: %d valeurs reçues --> %f valeurs générées inférieures au seuil\n", cmp1 , pourcentage);
        swrite(1, buffer, strlen(buffer));
    }

    if(FILS2) {
        float pourcentage = nInf2 / (float) cmp2 * 100;
        char buffer[100];
        sprintf(buffer, "FILS 2: %d valeurs reçues --> %f valeurs générées inférieures au seuil\n" , cmp2, pourcentage);
        swrite(1, buffer, strlen(buffer));
    }
}

/// Programme principal

int main(int argc, char** argv) {
    printf("RAND_MAX = %d\n", RAND_MAX);
    printf("MAX_VAL  = %d  ==> valeurs aléatoires entre %d et %d\n", MAX_VAL, 0, MAX_VAL-1);
    printf("SEUIL = MAX_VAL/2 = %d  ==> valeurs inférieures au seuil: %.0f%%\n\n", SEUIL, POURCENT);

    printf("Pour une suite uniformément répartie dans l'intervalle [0,MAX_VAL[, "\
        "le pourcentage de valeurs aléatoires inférieures "\
        "au seuil MAX_VAL/2 devrait correspondre à %.2f%%.\n", POURCENT);

    printf("Vérifions si c'est bien le cas.\n\n");

    // TODO
    ssigaction(SIGTSTP, handler1);
    ssigaction(SIGINT,  handler2);

    // PERE VERS FILS 1
    spipe(fd1);
    // PERE VERS FILS 2
    spipe(fd2);


    Pid1 = sfork();

    // VARIABLE
    int nombre;

    // VERIFICATION FORMULE 1
    if (Pid1 == 0) {
        // FILS
        close(fd1[1]);
        close(fd2[0]);
        close(fd2[1]);

        FILS1 = true;

        // LE PERE ENVOIE INFINIMENT DONC IL DOIS POUVOIR LIRE INFINIMENT
        while (1) {

            int Rsize = read(fd1[0], &nombre, sizeof(nombre));

            if(Rsize == 0){
                break;
            }

            cmp1++;
            
            // FORMULE 1 
            int final = nombre % MAX_VAL;

            if (final < SEUIL) {
                nInf1++;
            }

        }

        close(fd1[0]);
        printf("FIN DU FILS 1.\n");
        exit(0);
    }

    Pid2 = sfork();
    
    // VERIFICATION FORMULE 2
    if (Pid2 == 0){
        // FILS
        close(fd2[1]);
        close(fd1[0]);
        close(fd1[1]);
        FILS2 = true;

        while (1) {

            int Rsize = read(fd2[0], &nombre, sizeof(nombre));

            if(Rsize == 0) {
                break;
            }

            cmp2++;

            
            // FORMULE 2
            int final = (int) (nombre / (RAND_MAX + 1.0) * MAX_VAL);
            
            if(final < SEUIL) {
                nInf2++;
            }

        }

        close(fd2[0]);
        printf("FIN DU FILS 2.\n");
        exit(0);
    }

    while (1) {
        nombre = rand();

        swrite(fd1[1], &nombre, sizeof(nombre));
        swrite(fd2[1], &nombre, sizeof(nombre));
    }
}
