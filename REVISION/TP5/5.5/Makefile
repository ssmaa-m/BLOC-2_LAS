CFLAGS = -std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE

all : admin switch train

admin  : admin.c utils.c
	cc $(CFLAGS) admin.c utils.c -o admin

switch : switch.c utils.c
	cc $(CFLAGS) switch.c utils.c -o switch

train  : train.c utils.c
	cc $(CFLAGS) train.c utils.c -o train

clean  : 
	rm -f *.o admin switch train