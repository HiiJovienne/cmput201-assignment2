CC = gcc
CFLAGS = -Wall -Werror -std=c99

assg: src/assg.c src/assg.h src/main.c
	$(CC) $(CFLAGS) src/assg.c src/main.c -o assg

clean:
	rm -f assg
