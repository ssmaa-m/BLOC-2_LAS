CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

pgmInscription : pgmInscription.c utils.c
	cc $(CFLAGS) pgmInscription.c utils.c -o pgmInscription

createInscriptionRequests :  createInscriptionRequests.c
	cc $(CFLAGS) createInscriptionRequests.c -o createInscriptionRequests

clean : 
	rm -f *.o pgmInscription createInscriptionRequests