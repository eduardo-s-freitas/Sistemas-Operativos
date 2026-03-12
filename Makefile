CC = gcc
CFLAGS = -Wall -g -Iinclude

SRC = src
OBJ = obj
BIN = bin
TMP = tmp

CLIENT_SRC = $(wildcard $(SRC)/dclient/*.c)
SERVER_SRC = $(wildcard $(SRC)/dserver/*.c)

CLIENT_OBJ = $(patsubst $(SRC)/dclient/%.c, $(OBJ)/dclient_%.o, $(CLIENT_SRC))
SERVER_OBJ = $(patsubst $(SRC)/dserver/%.c, $(OBJ)/dserver_%.o, $(SERVER_SRC))

DCLIENT = $(BIN)/dclient
DSERVER = $(BIN)/dserver

all: $(DCLIENT) $(DSERVER)

$(DCLIENT): $(CLIENT_OBJ) | bin
	$(CC) $(CFLAGS) -o $@ $^

$(DSERVER): $(SERVER_OBJ) | bin
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ)/dclient_%.o: $(SRC)/dclient/%.c | obj
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJ)/dserver_%.o: $(SRC)/dserver/%.c | obj
	$(CC) $(CFLAGS) -c -o $@ $<

obj:
	mkdir -p $(OBJ)

bin:
	mkdir -p $(BIN)

fifos:
	mkdir -p tmp
	@if [ ! -p tmp/fifo_cltsvr ]; then mkfifo -m 0666 tmp/fifo_cltsvr; fi

clean:
	rm -rf $(OBJ)/*.o $(BIN)/* $(TMP)/*
