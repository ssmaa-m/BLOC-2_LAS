#include "socket.h"
#include "../utils/utils.h"

#define BACKLOG 5

int initSocketServer(int port) {
  int fd = ssocket();
  sbind(port, fd);
  slisten(fd, BACKLOG);
  return fd;
}

int initSocketClient(char *host, int port) {
  int fd = ssocket();
  sconnect(host, port, fd);
  return fd;
}
