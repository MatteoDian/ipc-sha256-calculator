# Makefile per progetto SHA-256 IPC

CC = gcc
CFLAGS = -Wall
LIBS = -lssl -lcrypto

TARGETS = server client
OBJS = server.o client.o

.PHONY: all clean

all: $(TARGETS)

server: server.c common.h
	$(CC) $(CFLAGS) server.c -o server $(LIBS)

client: client.c common.h
	$(CC) $(CFLAGS) client.c -o client $(LIBS)

clean:
	rm -f $(TARGETS) *.o log.txt
