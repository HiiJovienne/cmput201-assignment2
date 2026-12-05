CC = gcc
CFLAGS = -g -Wall -Wextra -Werror -std=c99

assg: src/assg.c src/assg.h
	$(CC) $(CFLAGS) src/assg.c -o assg

.PHONY: clean
clean:
	rm -f assg assg.plist
	rm -rf assg.dSYM
