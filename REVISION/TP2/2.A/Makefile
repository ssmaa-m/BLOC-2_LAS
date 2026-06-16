CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

ExA : ExA.c utils.c
	cc $(CFLAGS) ExA.c utils.c -o ExA

ExB : ExB.c utils.c
	cc $(CFLAGS) ExB.c utils.c -o ExB

ExC : ExC.c utils.c
	cc $(CFLAGS) ExC.c utils.c -o ExC

ExD : ExD.c utils.c
	cc $(CFLAGS) ExD.c utils.c -o ExD

clean : 
	rm -f *.o ExA ExB ExC ExD