CFLAGS=-std=c17 -pedantic -Wvla -Werror -Wall -D_DEFAULT_SOURCE
LIBS_PATH=./src/libs
UTILS_PATH=$(LIBS_PATH)/utils
SOCKET_PATH=$(LIBS_PATH)/socket
SRC_PATH=./src
OUT_PATH=./bin
CONTROLLER_PATH=$(SRC_PATH)/controller
ZOMBIE_PATH=$(SRC_PATH)/zombie
LABO_PATH=$(SRC_PATH)/labo

all : create_dir $(OUT_PATH)/zombie $(OUT_PATH)/controller $(OUT_PATH)/labo

create_dir :
	mkdir -p $(OUT_PATH)

# == labo ==

$(OUT_PATH)/labo.o: $(LABO_PATH)/labo.c $(LABO_PATH)/config_labo.h $(SOCKET_PATH)/socket_config.h
	$(CC) $(CFLAGS) -c $(LABO_PATH)/labo.c -o $(OUT_PATH)/labo.o
$(OUT_PATH)/labo: $(OUT_PATH)/labo.o $(OUT_PATH)/utils.o $(OUT_PATH)/socket.o
	$(CC) $(CFLAGS) $(OUT_PATH)/labo.o $(OUT_PATH)/utils.o $(OUT_PATH)/socket.o -o $(OUT_PATH)/labo

# == zombie ==

$(OUT_PATH)/zombie.o: $(ZOMBIE_PATH)/zombie.c $(ZOMBIE_PATH)/config_zombie.h $(SOCKET_PATH)/socket.h $(SOCKET_PATH)/socket_config.h
	$(CC) $(CFLAGS) -c $(ZOMBIE_PATH)/zombie.c -o $(OUT_PATH)/zombie.o

$(OUT_PATH)/zombie: $(OUT_PATH)/zombie.o $(OUT_PATH)/utils.o $(OUT_PATH)/socket.o
	$(CC) $(CFLAGS) $(OUT_PATH)/zombie.o $(OUT_PATH)/utils.o $(OUT_PATH)/socket.o -o $(OUT_PATH)/zombie

# == controller ==

$(OUT_PATH)/controller.o: $(CONTROLLER_PATH)/controller.c $(CONTROLLER_PATH)/config_controller.h $(SOCKET_PATH)/socket.h $(SOCKET_PATH)/socket_config.h $(UTILS_PATH)/utils.h
	$(CC) $(CFLAGS) -c $(CONTROLLER_PATH)/controller.c -o $(OUT_PATH)/controller.o

$(OUT_PATH)/controller: $(OUT_PATH)/controller.o $(OUT_PATH)/utils.o $(OUT_PATH)/socket.o
	$(CC) $(CFLAGS) $(OUT_PATH)/controller.o $(OUT_PATH)/utils.o $(OUT_PATH)/socket.o -o $(OUT_PATH)/controller

# == libraries ==

$(OUT_PATH)/socket.o: $(SOCKET_PATH)/socket.c $(SOCKET_PATH)/socket.h
	$(CC) $(CFLAGS) -c $(SOCKET_PATH)/socket.c -o $(OUT_PATH)/socket.o

$(OUT_PATH)/utils.o: $(UTILS_PATH)/utils.c
	$(CC) $(CFLAGS) -c $(UTILS_PATH)/utils.c -o $(OUT_PATH)/utils.o

clean:
	rm -r bin
