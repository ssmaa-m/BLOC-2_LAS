CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

4.1.a: 4.1.a.c utils.c
	cc $(CFLAGS) 4.1.a.c utils.c -o 4.1.a

4.1.b: 4.1.b.c utils.c
	cc $(CFLAGS) 4.1.b.c utils.c -o 4.1.b

4.1.c: 4.1.c.c utils.c
	cc $(CFLAGS) 4.1.c.c utils.c -o 4.1.c

clean : 
	rm -f *.o 4.1.a 4.1.b 4.1.c