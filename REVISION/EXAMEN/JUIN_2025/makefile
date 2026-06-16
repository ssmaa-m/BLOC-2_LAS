CFLAGS=-std=c17 -pedantic -Wall -Wvla -Werror -Wno-unused-variable -D_DEFAULT_SOURCE

capteur : capteur.c utils_v3.c 
	cc $(CFLAGS) capteur.c utils_v3.c -o capteur

imptot  : imptot.c utils_v3.c 
	cc $(CFLAGS) imptot.c utils_v3.c -o imptot
	
clean:
	rm -f *.o capteur imptot
	
		