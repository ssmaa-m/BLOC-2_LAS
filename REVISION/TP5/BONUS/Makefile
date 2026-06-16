CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

client  : client.c utils.c
	cc $(CFLAGS) client.c utils.c -o client

serveur : serveur.c utils.c
	cc $(CFLAGS) serveur.c utils.c -o serveur

admin   : admin.c utils.c
	cc $(CFLAGS) admin.c utils.c -o admin

clean   : 
	rm -f *.o client serveur admin

