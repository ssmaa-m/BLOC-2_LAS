#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "biblio.h"
#include "utils.h"

int main () {

    Livre* bibliotheque = NULL;
    int tailleL = 0;
    int tailleP = 0;
    Livre buffer;

    while(lireLivre(&buffer)){
        ajouterLivre(&bibliotheque , &tailleL , &tailleP , buffer);
    }

    afficherBib(bibliotheque , tailleL);
    free(bibliotheque);
}

bool lireLivre (Livre *l) {
    char ligne[MAX_TITRE + 2];
    if (readLimitedLine(ligne, MAX_TITRE + 2) <= 0) {
        return false;
    }
    strcpy(l->titre, ligne);
    if (readLimitedLine(ligne, MAX_AUTEURS + 2) <= 0){
        return false;
    }
    strcpy(l->auteurs, ligne);
    if (scanf("%ld\n",&l->isbn) != 1) {
        return false;
    }
    if (readLimitedLine(ligne,MAX_EDITEUR+2) <= 0) {
        return false;
    }
    strcpy(l->editeur, ligne);
    if (scanf("%d\n",&l->annee_edition) != 1) {
        return false;
    }
    if (readLimitedLine(ligne,MAX_TITRE+2) <= 0) {
        return false;
    }
    if ((l->genre = str2genre(ligne)) == -1) {
        return false;
    }
    readLimitedLine(ligne,MAX_TITRE+2);
    return true;
}

Genre str2genre (const char* chaine) {

    const char* genres[] = {
        "Bande dessinée",
        "Poésie",
        "Théâtre",
        "Roman",
        "Roman historique",
        "Littérature française",
        "Littérature étrangère",
        "Sciences",
        "Informatique",
        "Science-fiction",
        "Santé",
        "Histoire"
    };

    for(int i = 0; i < 12; i++){
        if(strcmp(chaine , genres[i]) == 0){
            return i;
        }
    }
    return -1;
}

const char* genre2str (Genre genre){

    const char* genres[] = {
        "Bande dessinée",
        "Poésie",
        "Théâtre",
        "Roman",
        "Roman historique",
        "Littérature française",
        "Littérature étrangère",
        "Sciences",
        "Informatique",
        "Science-fiction",
        "Santé",
        "Histoire"
    };

    return genres[genre];
}

void livre2str (const Livre *livre , char* buffer){
    sprintf(buffer , "Titre : %s - : Auteur : %s - Isbn : %ld - Editeur : %s - Année edition : %d - Genre : %s" , livre->titre , livre->auteurs , livre->isbn , livre->editeur , livre->annee_edition , genre2str(livre->genre));
}

void afficherBib (const Livre *bibliotheque , int taille){
    char buffer[MAX_LIGNE_LIVRE + 1];
    for(int i = 0; i < taille; i++){
        livre2str(&bibliotheque[i] , buffer);
        printf("%s\n", buffer);
    }
}

void ajouterLivre (Livre **bibliotheque , int *tailleL , int *tailleP , Livre livre){
    Livre* tableau = *bibliotheque;
    int logique    = *tailleL;
    int physique   = *tailleP;

    if(logique == physique){
        if(physique == 0){
            physique = 3;
        }else{
            physique = physique * 2;
        }
        
        tableau = realloc(tableau , physique * sizeof(Livre));

        if(tableau == NULL){
            return;
        }
    }
    tableau[logique] = livre;
    logique++;

    *bibliotheque = tableau;
    *tailleL = logique;
    *tailleP = physique;
}