#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#include "utils.h"

#define NUMBER_OF_ITERATIONS 10000000
#define FILENAME_WRITE "fwrite.bin"

int main () {

    int file = sopen(FILENAME_WRITE, O_WRONLY | O_CREAT | O_TRUNC, 0664);
    for(int i = 0; i < NUMBER_OF_ITERATIONS; i++){
        swrite(file, &i , sizeof(int));
    }
    sclose(file);
}