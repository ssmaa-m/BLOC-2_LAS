#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#include "socket.h"
#include "../utils/utils.h"

// PROGRAMME ZOMBIE
int createSocketServer (int PORT) {
    int FdSocket = ssocket();
    sbind(PORT, FdSocket);
    slisten(FdSocket, 1);
    return FdSocket;
}

// PROGRAMME CONTROLLER
int createSocketClient (char* IP, int PORT) {
    int FdSocket = ssocket();
    sconnect(IP, PORT, FdSocket);
    return FdSocket;
}