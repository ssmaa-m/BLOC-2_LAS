CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

pingpong : pingpong.c utils.c
	cc $(CFLAGS) pingpong.c utils.c -o pingpong

clean    : 
	rm -f *.o pingpong