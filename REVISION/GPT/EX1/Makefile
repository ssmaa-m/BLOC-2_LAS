CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

monChat : monChat.c utils.c
	cc $(CFLAGS) monChat.c utils.c -o monChat

clean   : 
	rm -f *.o monChat 