#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main () {

    printf("trois .. deux .. un ..\n");
    int childId = fork();

    // TJR METTRE UN \n QUAND ON FORK POUR VIDER LE BUFFER

    if(childId == -1){
        perror("Error");
        exit(1);
    }

    if(childId == 0) {
        printf("partez !\n");
    }
}