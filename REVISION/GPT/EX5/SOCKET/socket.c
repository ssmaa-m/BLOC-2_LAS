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

#include "socket.h"
#include "../UTILS/utils.h"

int createSocketServeur (int PORT) {
    int FdSocket = ssocket();
    sbind(PORT, FdSocket);
    slisten(FdSocket, 1);
    return FdSocket;
}

int createSocketClient (int PORT, char* IP) {
    int FdSocket = ssocket();
    sconnect(IP, PORT, FdSocket);
    return FdSocket;
}