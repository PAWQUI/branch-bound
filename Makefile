CC     = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=199309L

abey: t2.c
	$(CC) $(CFLAGS) -o abey t2.c

clean:
	rm -f abey
