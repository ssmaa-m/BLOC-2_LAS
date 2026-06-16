#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "utils.h"

int main () {

    int a = 5;
    
    swrite(1, "trois .. deux .. un ..\n" , sizeof("trois .. deux .. un ..\n"));
    int pid = sfork();
    printf("Valeur de retour : %d\n" , pid);

    if(pid == 0){
        // FILS
        swrite(1, "Partez !\n", sizeof("Partez !\n"));
        int b = a * 2;
        printf("Fils : Valeurs de a : %d\n" , a);
        printf("Fils : Valeurs de b : %d\n" , b);

    }else{
        // PERE
        int b = a * 5;
        printf("Parent : Valeurs de a : %d\n" , a);
        printf("Parent : Valeurs de b : %d\n" , b);
    }
}