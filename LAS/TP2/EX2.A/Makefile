CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

2.a.a : 2.a.a.c
	cc $(CFLAGS) 2.a.a.c -o 2.a.a

2.a.b : 2.a.b.c
	cc $(CFLAGS) 2.a.b.c -o 2.a.b

2.a.c : 2.a.c.c
	cc $(CFLAGS) 2.a.c.c -o 2.a.c

2.a.d : 2.a.d.c
	cc $(CFLAGS) 2.a.d.c -o 2.d.c

clean : 
	rm -f *.o 2.a.a 2.a.b 2.a.c 2.d.c