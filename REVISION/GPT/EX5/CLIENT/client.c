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

int main (int argc , char* argv[]) {

    int Port   = SOCKET_PORT;
    char* Ip   = SOCKET_IP;

    if(argc == 3){
        Port = atoi(argv[1]);
        Ip   = argv[2];
    }

    int FdSocket = createSocketClient(Port,Ip);

    char chaine[MAX];
    int read1 = sread(0, chaine, MAX);

    chaine[read1 - 1] = '\0';

    swrite(FdSocket, chaine, strlen(chaine));

    char buffer[MAX];
    int read2 = sread(FdSocket, buffer, MAX);

    buffer[read2] = '\0';
    printf("REPONSE : %s\n" , buffer);

    sclose(FdSocket);
    exit(0);
}