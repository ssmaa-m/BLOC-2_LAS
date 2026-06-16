CCFLAGS=-std=c17 -pedantic -Wall -Wvla -Werror -Wno-unused-variable -D_DEFAULT_SOURCE

tcp_ping : tcp_ping.c utils.c
	$(CC) $(CCFLAGS) tcp_ping.c utils.c -o tcp_ping

clean : 
	rm -f *.o tcp_ping