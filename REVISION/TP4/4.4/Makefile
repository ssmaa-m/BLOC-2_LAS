CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

random : random.c utils.c
	cc $(CFLAGS) random.c utils.c -o random

clean : 
	rm -f *.o random