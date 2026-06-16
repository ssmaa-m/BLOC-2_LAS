CFLAGS=-std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

controller : ./src/controller/controller.c ./src/libs/socket/socket.c ./src/libs/utils/utils.c
	$(CC) $(CFLAGS) ./src/controller/controller.c ./src/libs/socket/socket.c ./src/libs/utils/utils.c -o controller

zombie : ./src/zombie/zombie.c ./src/libs/socket/socket.c ./src/libs/utils/utils.c
	$(CC) $(CFLAGS) ./src/zombie/zombie.c ./src/libs/socket/socket.c ./src/libs/utils/utils.c -o zombie

labo : ./src/labo/labo.c ./src/libs/socket/socket.c ./src/libs/utils/utils.c
	$(CC) $(CFLAGS) ./src/labo/labo.c ./src/libs/socket/socket.c ./src/libs/utils/utils.c -o labo

clean : 
	rm -f *.o controller zombie labo