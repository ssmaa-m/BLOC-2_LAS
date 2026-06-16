#include <stdio.h>
#include <stdlib.h>
#include "cryptPolybe.h" // HEADER
#include "utils.h"       // HEADER

int main () {

    printf("Entrez une chaine de caractère a decrypter :\n");
    char* chaine = readLine();

    printf("Voici votre chaine de caractere decrypter :\n");
    char* chaine_decrypter = decryptPolybe(chaine);
    printf("%s\n", chaine_decrypter);

    free(chaine);
    free(chaine_decrypter);
}