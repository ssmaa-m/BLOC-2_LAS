CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

locks : locks.c utils.c
	cc $(CFLAGS) locks.c utils.c -o locks

clean : 
	rm -f *.o locks 