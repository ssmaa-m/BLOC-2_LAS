CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

client: client.c utils.c
	cc $(CFLAGS) client.c utils.c -o client

clean : 
	rm -f *.o client