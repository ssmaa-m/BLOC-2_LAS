CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

client : ./CLIENT/client.c ./SOCKET/socket.c ./UTILS/utils.c 
	cc $(CFLAGS) ./CLIENT/client.c ./SOCKET/socket.c ./UTILS/utils.c -o client 

serveur : ./SERVEUR/serveur.c ./SOCKET/socket.c ./UTILS/utils.c  
	cc $(CFLAGS) ./SERVEUR/serveur.c ./SOCKET/socket.c ./UTILS/utils.c -o serveur

socket : ./SOCKET/socket.c ./UTILS/utils.c
	cc $(CFLAGS) ./SOCKET/socket.c ./UTILS/utils.c -o socket

clean   : 
	rm -f *.o client serveur socket