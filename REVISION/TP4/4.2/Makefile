CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

timer : timer.c utils.c
	cc $(CFLAGS) timer.c utils.c -o timer

clear : 
	rm -f *.o timer