CC = gcc
CFLAGS = -O2 -pthread -Wall -Wextra

all: race mutex

race: race.c
	$(CC) $(CFLAGS) -o race race.c

mutex: mutex.c
	$(CC) $(CFLAGS) -o mutex mutex.c

clean:
	rm -f race mutex
