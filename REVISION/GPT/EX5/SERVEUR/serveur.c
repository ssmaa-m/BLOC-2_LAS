#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "../UTILS/utils.h"
#include "../SOCKET/socket.h"

#define MAX 256


void handler (int signal) {
    // QUAND UN FILS SE TERMINE IL NETTOIE LES FILS MORT 
    swaitpid(-1, NULL, WNOHANG);
}

int main (int argc, char* argv[]) {

    ssigaction(SIGCHLD, handler);

    int Port = SOCKET_PORT;

    if(argc == 2){
        Port = atoi(argv[1]);
    }

    int FdSocket = createSocketServeur(Port);

    while (1) {
        int NewFd = saccept(FdSocket);

        int Child = sfork();

        if(Child == 0){
            // FILS

            // ON FERME IL SERT PLUS A RIEN
            sclose(FdSocket);

            char phrase[MAX];
            int Rsize = sread(NewFd, phrase, MAX);

            phrase[Rsize] = '\0';

            for (int i = 0; i < Rsize; i++){
                phrase[i] = toupper(phrase[i]);
            }

            swrite(NewFd, phrase, strlen(phrase));
            sclose(NewFd);
            exit(0);
        }
        sclose(NewFd);
    }
}