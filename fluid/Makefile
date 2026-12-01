CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: fluid

fluid: src/fluid.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: fluid
	./fluid

clean:
	rm -f fluid
