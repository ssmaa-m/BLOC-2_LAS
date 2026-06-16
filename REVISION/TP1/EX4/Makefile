CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

V1 : V1.c utils.c
	cc $(CFLAGS) V1.c utils.c -o V1

V2 : V2.c utils.c
	cc $(CFLAGS) V2.c utils.c -o V2

clean : 
	rm -f *.o V1 V2