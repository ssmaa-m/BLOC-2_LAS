CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

distributeur : distributeur.c utils.c
	cc $(CFLAGS) distributeur.c utils.c -o distributeur

ecran : ecran.c utils.c
	cc $(CFLAGS) ecran.c utils.c -o ecran

admin : admin.c utils.c
	cc $(CFLAGS) admin.c utils.c -o admin

clean : 
	rm -f *.o distributeur ecran admin