CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

script : script.c utils.c
	cc $(CFLAGS) script.c utils.c -o script

clean : 
	rm -f *.o script