#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include "utils.h"

int main () {

    int childId = sfork();

    if(childId == 0){
        char chaine[] = "4 5 6\n";
        int tailleChaine1 = strlen(chaine);

        write(1 , chaine , tailleChaine1);
        exit(5);
    }else{

        int status;
        swaitpid(childId , &status , 0);

        int code = WEXITSTATUS(status);
        printf("Exit code : %d\n", code);

        wait(NULL);
        char chaine[] = "1 2 3\n";
        int tailleChaine2 = strlen(chaine);

        write(1 , chaine , tailleChaine2);

    }
}