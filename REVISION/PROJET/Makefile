CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

controller : CONTROLLER/controller.c LIBS/UTILS/utils.c LIBS/SOCKET/socket.c
	cc $(CFLAGS) CONTROLLER/controller.c LIBS/UTILS/utils.c  LIBS/SOCKET/socket.c -o controller

zombie : ZOMBIE/zombie.c LIBS/UTILS/utils.c LIBS/SOCKET/socket.c
	cc $(CFLAGS) ZOMBIE/zombie.c LIBS/UTILS/utils.c LIBS/SOCKET/socket.c -o zombie

labo   : LABO/labo.c LIBS/UTILS/utils.c LIBS/SOCKET/socket.c
	cc $(CFLAGS) LABO/labo.c LIBS/UTILS/utils.c LIBS/SOCKET/socket.c -o labo
	
clean  : 
	rm -f *.o controller zombie labo