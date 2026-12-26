![C from the ground up: a chess rules engine, fractals and data structures in plain C](docs/header.png)

# C from the ground up

A chess rules engine whose move counts match published reference values, with fractals, a crossword generator and Conway's Game of Life, all in plain C.

Coursework from Fundamentals of Computing (CSE 20311) at the University of Notre Dame, Spring 2025. It starts with reading two integers.

## Chess

![Board after 1. e4 e5 2. Nf3 Nc6 3. Bb5 Nf6 4. O-O Nxe4 5. d4](docs/chess.png)

A two-player chess game drawn with X11. The rules live in [`chess_logic.c`](chess-engine-final-project/chess_logic.c), separate from the drawing, and cover castling, en passant, pins, check, checkmate and stalemate. Pawns always promote to a queen.

**How the rules are checked.** [`tests/perft.c`](chess-engine-final-project/tests/perft.c) counts every legal sequence of moves to a fixed depth and compares the totals with [published reference values](https://www.chessprogramming.org/Perft_Results). One wrong rule changes the count.

```
start position       depth 4    197,281   matches
kiwipete             depth 3     97,862   matches
rook endgame         depth 4     43,238   matches
```

The test found a real bug on its first run. The engine gave 97,903 for the second position, 41 too many. It was allowing queenside castling with a piece still standing on b1, a case that is easy to miss when playing by hand.

```bash
cd chess-engine-final-project
make test                 # rules only, no display needed
make && ./project         # play it (Linux x86-64 with X11)
```

## Fractals

![Six recursive figures](docs/fractals.png)

Eight recursive figures, from a Sierpinski triangle to a Barnsley fern. Keys `1` to `8` choose one.

## Everything else

| Folder | What it does |
|---|---|
| [`crossword-generator`](crossword-generator) | Places a word list on a crossword board, retries the words that did not fit, then runs an anagram game. Its README covers a look-ahead scoring idea borrowed from chess, and why it lost to the simpler method. |
| [`game-of-life`](game-of-life) | Conway's Game of Life, interactive or from a script of commands |
| [`gfx-shapes-motion`](gfx-shapes-motion) | Animation and mouse input with a small X11 library |
| [`structs-path-states`](structs-path-states) | Structs, CSV parsing, code split across files |
| [`file-sayings-letterfreq`](file-sayings-letterfreq) | File input, string search, letter frequencies |
| [`arrays-grades-football-primes`](arrays-grades-football-primes) | Arrays: statistics, a prime sieve, queries over football records |
| [`menu-calc-quadratics-polar`](menu-calc-quadratics-polar) | Functions and menus |
| [`ascii-graph-loan-table`](ascii-graph-loan-table) | Text plots and loan amortization |
| [`basic-arithmetic-io`](basic-arithmetic-io) | The first two programs |

The graphics programs use `gfx`, a course library supplied as a compiled object file for Linux x86-64.
