CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

carrefour : carrefour.c utils.c 
	cc $(CFLAGS) carrefour.c utils.c -o carrefour

clean : 
	rm -f *.o carrefour