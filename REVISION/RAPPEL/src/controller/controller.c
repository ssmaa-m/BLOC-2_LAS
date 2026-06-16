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
#include <string.h>

#include "../libs/utils/utils.h"
#include "../libs/socket/socket.h"
#include "controller.h"

int main (int argc, char* argv[]) {

    if(argc != 3) {
        printf("Vous n'avez pas les bons arguments.\n");
        exit(0);
    }

    int Port = atoi(argv[2]);
    int FdSocket = createSocketClient(argv[1], Port);

    int Child = sfork();

    if(Child == 0){
        // FILS (LECTURE)

        while (1) {
            char donnees[MAX_COMMANDE];
            int Rsize = sread(FdSocket, donnees, MAX_COMMANDE);

            if(Rsize == 0){
                break;
            }

            donnees[Rsize] = '\0';

            printf("%s", donnees);
        }

        exit(0);

    } else {
        // PERE (ECRITURE)

        while (1) {
            char commande[MAX_COMMANDE];
            int Rsize = sread(0, commande, MAX_COMMANDE);

            if(Rsize == 0) {
                shutdown(FdSocket, SHUT_WR);
                break;
            }

            commande[Rsize] = '\0';

            swrite(FdSocket, commande, strlen(commande));
        }

    }
    swaitpid(Child, NULL, 0);
    sclose(FdSocket);
    exit(0);
}