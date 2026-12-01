CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: broad

broad: src/broad.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: broad
	./broad

clean:
	rm -f broad
