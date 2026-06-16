CCFLAGS=-std=c17 -pedantic -Wall -Wvla -Werror -Wno-unused-variable -D_DEFAULT_SOURCE

client : client.c utils.c
	$(CC) $(CCFLAGS) client.c utils.c -o client

server : server.c utils.c
	$(CC) $(CCFLAGS) server.c utils.c -o server

clean : 
	rm -f *.o client server