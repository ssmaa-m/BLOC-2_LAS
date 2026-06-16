#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <string.h>

#include "../LIBS/UTILS/utils.h"
#include "../LIBS/SOCKET/configuration.h"
#include "../LIBS/SOCKET/socket.h"
#include "labo.h"

int main (int argc, char* argv[]) {

    // PROCESSUS LABO

    int PORT = SERVER_PORT;

    if(argc == 2){
        PORT = atoi(argv[1]);
    }

    char CHAINE_PORT[15];
    sprintf(CHAINE_PORT, "%d", PORT);

    int Pid_Z = sfork();

    if(Pid_Z == 0){
        // PROCESSUS ZOMBIE
        sexecl("./zombie", "zombie", CHAINE_PORT, NULL);

        exit(1);
    } 
    sleep(1);

    int Pid_C = sfork();

    if(Pid_C == 0){
        // PROCESSUS CONTROLLER
        sexecl("./controller", "controller", SERVER_IP, CHAINE_PORT, NULL);

        exit(1);
    }
    
    // IL ATTEND QUE LE CONTROLLER MEURT (LABO)
    swaitpid(Pid_C, NULL, 0);
    // IL ENVOIE UN SIGNAL AU ZOMBIE POUR DIRE QUE LE CONTROLLER A FINI (LABO)
    skill(Pid_Z, SIGTERM);
    // IL ATTEND QUE LE ZOMBIE MEURT (LABO)
    swaitpid(Pid_Z, NULL, 0);
    
}