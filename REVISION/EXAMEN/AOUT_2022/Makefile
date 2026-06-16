gcc -std=c11 -pedantic -Wall -Wvla -Werror  -Wno-unused-variable -D_DEFAULT_SOURCE:

client : client.c utils_v1.c 
	cc $(CFLAGS) client.c utils_v1.c -o client

server : server.c utils_v1.c
	cc $(CFLAGS) server.c utils_v1.c -o server

testmult : testmult.c utils_v1.c 
	cc $(CFLAGS) testmult.c utils_v1.c -o testmult

clean : 
	rm -f *.o client server
