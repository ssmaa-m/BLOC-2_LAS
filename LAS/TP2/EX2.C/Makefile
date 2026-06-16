CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

2.c.a : 2.c.a 
	cc $(CFLAGS) 2.c.a.c utils.c -o 2.c.a

2.c.d : 2.c.d
	cc $(CFLAGS) 2.c.d.c utils.c -o 2.c.d

clean : 
	rm -f *.o 2.c.a 2.c.d