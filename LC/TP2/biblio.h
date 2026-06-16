#ifndef _BIBLIO_H_
#define _BIBLIO_H_

#include <stdbool.h>

// ON RAJOUTE +1 POUR LE \0 CAR 128 , 80 ou 50 est le MAX
#define MAX_TITRE       128
#define MAX_AUTEURS     80
#define MAX_EDITEUR     50
#define MAX_LIGNE_LIVRE (MAX_TITRE + MAX_AUTEURS + MAX_EDITEUR + 50)


typedef enum Genre { 
    BANDE_DESSINEE , 
    POESIE,
    THEATRE,
    ROMAN, 
    ROMAN_HISTORIQUE,
    LITTERATURE_FR,
    LITTERATURE_ET,
    SCIENCES,
    INFORMATIQUE,
    SCIENCE_FICTION,
    SANTE,
    HISTOIRE
} Genre;

typedef struct Livre {
    char titre[MAX_TITRE + 1];
    char auteurs[MAX_AUTEURS + 1];
    long isbn;
    char editeur[MAX_EDITEUR + 1];
    int annee_edition;
    Genre genre;
} Livre;


bool lireLivre  (Livre *livre);
Genre str2genre (const char* chaine);
const char* genre2str (Genre genre);
void livre2str    (const Livre *livre , char* buffer);
void afficherBib  (const Livre *bibliotheque , int taille);
void ajouterLivre (Livre **bibliotheque , int *tailleL , int *tailleP , Livre livre);


#endif