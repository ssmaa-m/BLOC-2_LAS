gcc -std=c11 -pedantic -Wall -Wvla -Werror -Wno-unused-variable -D_DEFAULT_SOURCE:

pipes : pipes.c utils_v2.c
	cc $(CFLAGS) pipes.c utils_v2.c -o pipes

countingsort : countingsort.c utils_v2.c 
	cc $(CFLAGS) countingsort.c utils_v2.c -o countingsort

clean : 
	rm -f *.o pipes countingsort