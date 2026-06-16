#include <stdio.h>
#include <stdlib.h>
#include "cryptROT13.h" // HEADER
#include "utils.h"      // HEADER

int main () {

    printf("Entrez une chaine de caractère a encrypter :\n");
    char* chaine = readLine();

    printf("Voici votre chaine de caractere encrypter :\n");
    char* chaine_encrypter = encryptROT13(chaine);
    printf("%s\n", chaine_encrypter);

    free(chaine);
    free(chaine_encrypter);
}