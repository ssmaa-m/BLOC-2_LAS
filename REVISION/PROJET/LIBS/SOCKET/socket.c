#include <stdio.h>
#include <stdlib.h>

#include "../UTILS/utils.h"
#include "configuration.h"
#include "socket.h"

#define BACKLOG 5

int createServerSocket (int PORT) {
    int FdSocket = ssocket();
    sbind(SERVER_PORT, FdSocket);
    slisten(FdSocket, BACKLOG);
    return FdSocket;
}

int createClientSocket (int PORT, char* IP) {
    int FdSocket = ssocket();
    sconnect(SERVER_IP, SERVER_PORT, FdSocket);
    return FdSocket;
}