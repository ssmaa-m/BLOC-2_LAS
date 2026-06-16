#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#include "utils.h"

#define SERVER_PORT 5556
#define SERVER_IP   "127.0.0.1"
#define MAX_CHAINE  256


int main () {

    int FdSocket = ssocket();
    int connect  = sconnect(SERVER_IP, SERVER_PORT, FdSocket);

    if(connect == -1){
        printf("Erreur connect.\n");
    }

    char buffer[MAX_CHAINE];
    printf("Message :\n");
    fgets(buffer, MAX_CHAINE, stdin);
    int Wsize = swrite(FdSocket, buffer, strlen(buffer) - 1);


    char reponse[MAX_CHAINE];
    int Rsize = sread(FdSocket, reponse, MAX_CHAINE);

    printf("%s\n", reponse);

    close(FdSocket);
}