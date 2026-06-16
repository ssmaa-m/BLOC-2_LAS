#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
 
#include "utils.h"

#define TIMEOUT 3   // # secondes avant de considérer qu'un ping a échoué

//************************************************
//   FONCTIONS
//************************************************

/**
 * PRE: a,b: deux timeval (temps écoulé depuis le Unix Epoch)
 * RES: renvoie la différence en millisecondes entre les deux timeval a et b
 */
double diff_ms (struct timeval a, struct timeval b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 +
           (b.tv_usec - a.tv_usec) / 1000.0;
}

/**
 * PRE : serverIP   : the server IP address
 *       serverPort : the port for the socket
 *       sockfd   : socket file descriptor sockfd successufully created with ssocket.
 * POST : on success, connect a socket to the specified address/port
 *        and return 0 ; on failure, return -1
 */
int unsafe_connect(char *serverIP,int serverPort, int sockfd ){
  struct sockaddr_in addr;
  memset(&addr,0,sizeof(addr)); /* en System V */
  addr.sin_family = AF_INET;
  addr.sin_port = htons(serverPort);
  inet_aton(serverIP,&addr.sin_addr);
  return connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));
}

//************************************************
//   MAIN
//************************************************

int main(int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(stderr, "Usage : %s <hostname> <port1> [port2] ...\n", argv[0]);
        exit(1);
    }

    // TODO
    char nom[INET6_ADDRSTRLEN];

    bool resultat = hostname_to_ip(argv[1], nom);

    if(!resultat) {
        printf("Erreur lors de la recuperation de L'IP.\n");
        exit(1);
    }

    printf("Résolution : %s -> %s\n", argv[1], nom);

    for(int i = 2; i < argc; i++){

        int FdSocket = ssocket();

        struct timeval debut;
        struct timeval fin;

        gettimeofday(&debut, NULL);

        int reponse = unsafe_connect(nom, atoi(argv[i]), FdSocket);

        if(reponse == -1){
            printf("Testing %s ... FAIL\n", argv[i]);
            close(FdSocket);
            continue;
        }

        gettimeofday(&fin, NULL);
        

        double difference = diff_ms(debut,fin);

        if(difference > TIMEOUT * 1000){
            printf("Testing %s ... FAIL (timeout)\n", argv[i]);
        } else {
            printf("Testing %s ... OK (%.2f ms)\n", argv[i],difference);
        }
        close(FdSocket);
    }
}