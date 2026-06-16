#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#include "utils.h"

#define SOCKET_PORT 5556
#define SOCKET_IP   "127.0.0.1"
#define MAX_CHAINE  256

int main () {

    int FdSocket = ssocket();
    int bind     = sbind(SOCKET_PORT, FdSocket);

    if(bind == -1){
        printf("Erreur avec bind.\n");
        exit(1);
    }

    int listen  = slisten(FdSocket, 1);

    if(listen == -1){
        printf("Erreur avec listen.\n");
        exit(1);
    }

    while (1) {
        int FdClient = saccept(FdSocket);

        char buffer[MAX_CHAINE];
        int Rsize = sread(FdClient, buffer, MAX_CHAINE);

        if(strcmp(buffer, "SHUTDOWN!") == 0){
            break;
        }

        char text[100];
        sprintf(text, "ACK %d %s\n", Rsize, getTime());

        int Wsize = swrite(FdClient, text, strlen(text));

        close(FdClient);
    }
    close(FdSocket);
}