CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

programme : programme.c utils.c
	cc $(CFLAGS) programme.c utils.c -o programme

clean     : 
	rm -f *.o programme