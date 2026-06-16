CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

calculateur : calculateur.c utils.c 
	cc $(CFLAGS) calculateur.c utils.c -o calculateur

clean : 
	rm -f *.o calculateur
