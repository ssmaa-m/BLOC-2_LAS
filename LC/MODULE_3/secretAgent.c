#include <stdio.h>
#include <stdlib.h>

#include "cryptROT13.h"
#include "cryptPolybe.h"
#include "cryptMorse.h"
#include "utils.h"

int main () {

    int choixPrincipal;
    int choixCode;
    char* resultat;
    char* chaine;

    while (1) {

        printf("---MENU----\n");
        printf("1. Cyptage\n");
        printf("2. Décryptage\n");
        printf("Entrez votre choix (Ctrl-D pour terminer) :\n");

        if(scanf("%d" , &choixPrincipal) != 1){
            break;
        };
        
        printf("1. ROT13\n");
        printf("2. Polybe\n");
        printf("3. Morse\n");
        printf("Entrez votre choix :\n");

        if(scanf("%d" , &choixCode) != 1){
            break;
        };

        getchar();

        printf("Entrez une chaine de caractère a encrypter :\n");
        chaine = readLine();

        switch(choixPrincipal){
            case 1 :
            switch(choixCode) {

                case 1 : 
                resultat = encryptROT13(chaine);  
                break;

                case 2 : 
                resultat = encryptPolybe(chaine);  
                break;

                case 3:
                resultat = encryptMorse(chaine);
                break;

                default:
                printf("Code invalide\n");
                free(chaine);
                continue;

            }
            break;

            case 2 : 
            switch (choixCode) {

                case 1 : 
                resultat = decryptROT13(chaine);
                break;

                case 2 : 
                resultat = decryptPolybe(chaine); 
                break;

                case 3:
                resultat = decryptMorse(chaine);  
                break;

                default:
                printf("Code invalide\n");
                free(chaine);
                continue;
            }
            break;

            default:
            printf("Code invalide\n");
            free(chaine);
            continue;
        }

        printf("Résultat : %s\n" , resultat);
        free(chaine);
        free(resultat);
    }
}