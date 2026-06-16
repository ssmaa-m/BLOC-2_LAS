CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

dashboard : dashboard.c utils.c
	cc $(CFLAGS) dashboard.c utils.c -o dashboard

radar : radar.c utils.c
	cc $(CFLAGS) radar.c utils.c -o radar

clean : 
	rm -f *.o dashboard radar