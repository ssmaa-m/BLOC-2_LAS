#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#include "../libs/utils/utils.h"
#include "../libs/socket/socket.h"

#define TAILLE 10

int main (int argc, char* argv[]) {

    int Port = 0;

    if(argc == 2){
        Port = atoi(argv[1]);
    } else {
        Port = SERVER_PORT;
    }

    char buffer[TAILLE];
    sprintf(buffer, "%d", Port);

    int Child1 = sfork();

    if(Child1 == 0){
        // FILS
        sexecl("./zombie", "zombie", buffer, NULL);
    }

    int Child2 = sfork();

    if(Child2 == 0){
        sexecl("./controller", "controller", SERVER_IP, buffer, NULL);
    }

    // dabord le controlleur meurt
    swaitpid(Child2, NULL, 0);
    // PUIS ON TUE LE ZOMBIE QUI EST LE PROGRAMME PRINCIPAL
    skill(Child1, SIGTERM);
    swaitpid(Child1, NULL, 0);
    exit(0);
}