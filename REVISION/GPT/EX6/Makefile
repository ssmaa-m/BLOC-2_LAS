CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

majuscule : majuscule.c utils.c
	cc $(CFLAGS) majuscule.c utils.c -o majuscule

clean : 
	rm -f *.o majuscule