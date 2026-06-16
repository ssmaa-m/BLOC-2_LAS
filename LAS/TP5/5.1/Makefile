CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

radar: radar.c utils.c
	cc $(CFLAGS) radar.c utils.c -o radar

dasboard: dashboard.c utils.c
	cc $(CFLAGS) dashboard.c utils.c -o dashboard

clean : 
	rm -f *.o radar dashboard