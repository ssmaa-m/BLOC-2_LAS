#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include "utils.h"

int main () {

    int pidChild = sfork();

    if(pidChild == 0){
        // FILS 
        while(1) {
            sleep(1);
        }
    } else {
        // PERE
        exit(1);
    }

}