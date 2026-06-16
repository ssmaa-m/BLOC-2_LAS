CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

famille1 : famille1.c utils.c 
	cc $(CFLAGS) famille1.c utils.c -o famille1

famille2 : famille2.c utils.c 
	cc $(CFLAGS) famille2.c utils.c -o famille2

clean : 
	rm -f *.o famille1 famille2