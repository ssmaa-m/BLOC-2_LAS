#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "utils.h"

#define SERVER_PORT 80

#define PERM 0666

int initSocketClient(char * serverIP, int serverPort) {
    int FdSocket = ssocket();
    sconnect(serverIP, serverPort, FdSocket);
    return FdSocket;
}

int main () {
    int FdOpen = sopen("sitemap.txt", O_RDONLY, PERM);

    char** tableau = readFileToTable(FdOpen);

    char buffer[INET6_ADDRSTRLEN];

    bool resultat = hostname_to_ip("courslinux.vinci.be", buffer);

    if(!resultat){
        exit(1);
    }

    printf("IPv4 courslinux.vinci.be : %s\n", buffer);

    int index = 0;
    while (tableau[index] != NULL) {
        int FdSocket = initSocketClient(buffer, SERVER_PORT);

        char pageName[256];
        sprintf(pageName,"%s",strrchr(tableau[index],'/')+1);
        
        printf("Ligne : %s Page Name : %s\n", tableau[index], pageName);


        char requette[1000];
        sprintf(requette, "GET %s HTTP/1.0\r\nhost: courslinux.vinci.be\r\n\r\n", tableau[index]);

        int Wsize = swrite(FdSocket, requette, strlen(requette));

        int FdOpen = sopen(pageName, O_CREAT | O_WRONLY | O_TRUNC, PERM);

        char buffer[1024];

        while(1){
            int Rsize = sread(FdSocket, buffer, sizeof(buffer));

            if(Rsize == 0) {
                break;
            }

            int Wsize = swrite(FdOpen, buffer, Rsize);
        }
        index++;
        close(FdSocket);
    }
    close(FdOpen);
}