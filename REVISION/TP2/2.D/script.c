#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

#include "utils.h"

#define MAX 20

int main () {

    // a)
    printf("Nom du fichier script :\n");

    char nom[22];
    int Rsize = sread(0, nom, MAX + 1);

    if(nom[Rsize - 1] == '\n'){
        nom[Rsize - 1] = '\0';
    }

    // b)
    int Osize = sopen(nom, O_TRUNC | O_CREAT | O_WRONLY, 0700);

    // c)
    int Pid1 = sfork();

    if(Pid1 == 0){
        // FILS
        sexecl("/bin/ls" , "ls" , "-l" , nom, NULL);

    } else {
        // PERE
        wait(NULL);
    }
    
    swrite(Osize, "#!/bin/bash\n", sizeof("#!/bin/bash\n") - 1);


    // e)
    printf("Contenue du script :\n");

    char script[22];
    while(1){
        int ReadSize = sread(0, script, MAX + 1);

        if(ReadSize != 0){
            swrite(Osize, script, ReadSize);
        }else{
            break;
        }
    }

    // f)
    int Pid2 = sfork();
    if(Pid2 == 0){
        sexecl("/bin/cat" , "cat", nom, NULL);
    }else{
        wait(NULL);
    }

    // g)
    close(Osize);
    // MAX + 2 (. et /) et 1 pour le \0
    char tableau[25] = "./";
    strcat(tableau,nom);
    sexecl(tableau , tableau, NULL);
}