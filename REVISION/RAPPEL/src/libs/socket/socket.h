#ifndef _SOCKET_H_
#define _SOCKET_H_

#define SERVER_PORT 8087
#define SERVER_IP   "127.0.0.1"

int createSocketServer(int PORT);
int createSocketClient (char* IP, int PORT);

#endif