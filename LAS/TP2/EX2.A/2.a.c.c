#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main () {

    char chaine[] = "trois .. deux .. un ..\n";
    int tailleChaine = strlen(chaine);
    write(1 , chaine , tailleChaine);

    int childId = fork();

    if(childId == -1){
        perror("Error");
        exit(1);
    }

    if(childId == 0) {
        char msg[] = "partez !\n";
        int taille = strlen(msg);
        write(1, msg , taille);
    }
}