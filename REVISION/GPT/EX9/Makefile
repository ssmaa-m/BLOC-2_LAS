CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

station : station.c utils.c 
	cc $(CFLAGS) station.c utils.c -o station

clean : 
	rm -f *.o station