CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

encryptPolybe : encryptPolybe.o cryptPolybe.o utils.o
	cc $(CFLAGS) -o encryptPolybe encryptPolybe.o cryptPolybe.o utils.o

decryptPolybe : decryptPolybe.o cryptPolybe.o utils.o
	cc $(CFLAGS) -o decryptPolybe decryptPolybe.o cryptPolybe.o utils.o

cryptPolybe.o : cryptPolybe.c cryptPolybe.h
	cc $(CFLAGS) -c cryptPolybe.c

encryptPolybe.o : encryptPolybe.c cryptPolybe.h utils.h
	cc $(CFLAGS) -c encryptPolybe.c

decryptPolybe.o : decryptPolybe.c cryptPolybe.h utils.h
	cc $(CFLAGS) -c decryptPolybe.c

utils.o : utils.c utils.h
	cc $(CFLAGS) -c utils.c

clean :
	rm -f *.o encryptPolybe decryptPolybe