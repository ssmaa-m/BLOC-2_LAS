M1 = ../MODULE_1
M2 = ../MODULE_2

CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE -I$(M1) -I$(M2)

secretAgent : secretAgent.o cryptMorse.o cryptPolybe.o cryptROT13.o utils.o
	cc $(CFLAGS) -o secretAgent secretAgent.o cryptMorse.o cryptPolybe.o cryptROT13.o utils.o

secretAgent.o : secretAgent.c $(M1)/cryptROT13.h $(M2)/cryptPolybe.h cryptMorse.h utils.h
	cc $(CFLAGS) -c secretAgent.c

cryptROT13.o : $(M1)/cryptROT13.c $(M1)/cryptROT13.h
	cc $(CFLAGS) -c $(M1)/cryptROT13.c

cryptPolybe.o : $(M2)/cryptPolybe.c $(M2)/cryptPolybe.h
	cc $(CFLAGS) -c $(M2)/cryptPolybe.c

cryptMorse.o : cryptMorse.c cryptMorse.h
	cc $(CFLAGS) -c cryptMorse.c

utils.o : utils.c utils.h
	cc $(CFLAGS) -c utils.c

clean :
	rm -f *.o secretAgent
