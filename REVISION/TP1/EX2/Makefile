CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

lireEtEcrire : lireEtEcrire.c utils.c
	cc $(CFLAGS) lireEtEcrire.c utils.c -o lireEtEcrire

clean : 
	rm -f *.o lireEtEcrire