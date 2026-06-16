CCFLAGS=-std=c17 -pedantic -Wall -Wvla -Werror -Wno-unused-variable -D_DEFAULT_SOURCE

client : client.c utils.c
	$(CC) $(CCFLAGS) client.c utils.c -o client

clean  :
	rm -f *.o client