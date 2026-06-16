#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "utils.h"

int main () {

    int pid = sfork();

    if(pid == 0){
        // FILS 
        printf("4 5 6\n");

    }else {
        // PERE 
        swait(NULL);
        printf("1 2 3\n");
    }
}