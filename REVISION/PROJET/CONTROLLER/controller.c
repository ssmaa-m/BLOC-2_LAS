#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#include "../LIBS/UTILS/utils.h"
#include "../LIBS/SOCKET/configuration.h"
#include "../LIBS/SOCKET/socket.h"
#include "controller.h"

int main (int argc, char* argv[]) {

    if(argc != 3){
        printf("Le nombre d'argument n'est pas bon.\n");
        exit(1);
    }

    char* SOCKET_IP   = argv[1];
    int   SOCKET_PORT = atoi(argv[2]);

    int FdSocket = createClientSocket(SOCKET_PORT, SOCKET_IP);

    int Pid = sfork();

    if(Pid == 0){
        // FILS
        while (1) {

            char buffer[MAX_RETURN];
            int Rsize = sread(FdSocket, buffer, MAX_RETURN - 1);

            if(Rsize == 0){
                break;
            }

            buffer[Rsize] = '\0';

            printf("Resultat : %s", buffer);
        }
        sclose(FdSocket);
        exit(0);

    } else {
        // PERE

        while (1) {
            char buffer[MAX_COMMANDE];
            int Rsize = sread(0, buffer, MAX_COMMANDE);

            if(Rsize == 0){
                shutdown(FdSocket, SHUT_WR);
                break;
            } else {
                swrite(FdSocket, buffer, Rsize);
            }
        }
    }
    sclose(FdSocket);
    waitpid(Pid, NULL, 0);
}