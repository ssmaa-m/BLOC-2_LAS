#ifndef _SOCKET_H_
#define _SOCKET_H_

#define SOCKET_PORT 8795
#define SOCKET_IP   "127.0.0.1"

int createSocketServeur(int PORT);
int createSocketClient(int PORT, char* IP);

#endif