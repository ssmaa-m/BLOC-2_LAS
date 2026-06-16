#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main () {

    int a = 5;
    int pidChild = fork();

    if(pidChild == -1){
        perror("Error");
        exit(1);
    }

    printf("La variable childId vaut %d\n" , pidChild);

    if(pidChild == 0) {

        int b = a * 2;
        printf("a = %d, b = %d\n", a, b);

    } else {

        int b = a * 5;
        printf("a = %d, b = %d\n", a, b);

    }

}