CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

timeoutShell : timeoutShell.c utils.c
	cc $(CFLAGS) timeoutShell.c utils.c -o timeoutShell

clean  : 
	rm -f *.o timeoutShell