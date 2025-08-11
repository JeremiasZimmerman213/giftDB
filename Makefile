CC=gcc
CFLAGS=-Wall -Wextra -std=c99

all: server client

server: server.c database.c database.h
	$(CC) $(CFLAGS) -o server server.c database.c

client: client.c database.c database.h
	$(CC) $(CFLAGS) -o client client.c database.c

clean:
	rm -f server client