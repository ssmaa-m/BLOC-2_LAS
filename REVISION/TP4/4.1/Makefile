CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

A : A.c utils.c
	cc $(CFLAGS) A.c utils.c -o A

B : B.c utils.c
	cc $(CFLAGS) B.c utils.c -o B

C : C.c utils.c
	cc $(CFLAGS) C.c utils.c -o C

clean : 
	rm -f *.o A B C