CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
# gfx.o was built without position-independent code, hence -no-pie
LIBS = -no-pie -lX11 -lm

OBJS = project.o chess_logic.o gfx_chess.o  

all: project

project: $(OBJS)
	$(CC) $(OBJS) gfx.o -o $@ $(LIBS)   

project.o: project.c gfx_chess.h chess_logic.h gfx.h
	$(CC) $(CFLAGS) -c project.c

chess_logic.o: chess_logic.c chess_logic.h
	$(CC) $(CFLAGS) -c chess_logic.c

gfx_chess.o: gfx_chess.c gfx_chess.h chess_logic.h gfx.h
	$(CC) $(CFLAGS) -c gfx_chess.c

# Check the rules engine against published perft counts. Needs no X11.
test: tests/perft.c chess_logic.c chess_logic.h
	$(CC) $(CFLAGS) -O2 tests/perft.c chess_logic.c -o tests/perft
	./tests/perft | grep -E 'depth|failed'

clean:
	rm -f project.o chess_logic.o gfx_chess.o project tests/perft

.PHONY: all test clean

