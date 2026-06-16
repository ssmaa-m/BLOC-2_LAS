#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "utils.h"

#define SERVER_IP "courslinux.vinci.be"
#define SERVER_PORT 80

int initSocketClient(char * serverIP, int serverPort) {

  char IP[100];
  hostname_to_ip(serverIP , IP);

  int serverSocket = socket(AF_INET , SOCK_STREAM , 0);

  if(serverSocket == -1){
    perror("Error socket.\n");
    exit(1);
  }

  struct sockaddr_in serverAddr;
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_port   = htons(serverPort);
  inet_aton(IP, &serverAddr.sin_addr);

  if(connect(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == -1){
    perror("Error connection.\n");
    exit(1);
  }

  return serverSocket;
}

int main () {

    // CREE LE FD
    int fd = sopen("sitemap.txt", O_RDONLY , 0);
    // LIRE FICHIER
    char** tableau = readFileToTable(fd);

    int i = 0;
    while(tableau[i] != NULL){
        int socket = initSocketClient(SERVER_IP , SERVER_PORT);

        if(socket == -1){
            perror("Error socket");
            exit(1);
        }

        char* url = tableau[i];
        char* chemin = strstr(url, "courslinux.vinci.be");
        chemin = strchr(chemin , '/');



        i++;
    }

}