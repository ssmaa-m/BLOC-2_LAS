CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

pipe : pipe.c utils.c
	cc $(CFLAGS) pipe.c utils.c -o pipe

clean : 
	rm -f *.o pipe