CFLAGS ?= -O2 -Wall -Wextra
SIZE ?= 6
SYMBOLS ?= .@
SEED ?= 42

.PHONY: all run clean
.DELETE_ON_ERROR:

all: maze maze1 maze2 maze3

maze1.c: maze.c 01-size.patch
	patch -s -F 0 -o $@ $^

maze2.c: maze1.c 02-symbols.patch
	patch -s -F 0 -o $@ $^

maze3.c: maze2.c 03-seed.patch
	patch -s -F 0 -o $@ $^

maze maze1 maze2 maze3: %: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

run: all
	./maze
	./maze1 "$(SIZE)"
	./maze2 "$(SYMBOLS)" "$(SIZE)"
	./maze3 "$(SEED)" "$(SYMBOLS)" "$(SIZE)"

clean:
	rm -f maze maze1 maze2 maze3 maze1.c maze2.c maze3.c
