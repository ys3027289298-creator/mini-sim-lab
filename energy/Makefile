CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: energy

energy: src/energy.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: energy
	./energy

clean:
	rm -f energy
