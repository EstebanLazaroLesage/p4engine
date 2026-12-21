# p4engine

A Connect Four engine in C, written above all to learn how to work with
bitboards.

The whole board fits in two 64-bit integers, and the rules of the game come
down to a few bit operations: one addition drops a piece, two shifts find four
in a row. The AI on top of it is a minimax search with alpha-beta pruning that
looks 21 moves ahead, and plays perfectly from 20 pieces on. No dependencies
beyond the C library.

```sh
make && ./p4engine red
```

## Table of contents

- [Quick start](#quick-start)
- [Why bitboards](#why-bitboards)
- [How I built it](#how-i-built-it)
- [Bitboard tricks](#bitboard-tricks)
- [The AI](#the-ai)
- [Strength](#strength)
- [The display](#the-display)
- [Project structure](#project-structure)
- [Next steps](#next-steps)
- [Resources](#resources)

## Quick start

It builds on macOS (the code includes `<libc.h>`) with `cc` and `make`. The
terminal needs UTF-8 and ANSI colors.

```sh
git clone https://github.com/EstebanLazaroLesage/p4engine.git
cd p4engine
make
./p4engine            # you'll be asked for your color
./p4engine yellow     # or give it right away; red always starts
```

To play, type a column number from `1` to `7`, or several at once: `4453` plays
four moves in a row. Other commands:

| Command               | Effect                                       |
|-----------------------|----------------------------------------------|
| `undo` (`u`)          | cancel your last move and the AI's reply     |
| `hint` (`h`)          | show the column the AI would choose          |
| `ai` (`a`)            | have the AI play your move                   |
| `vs red\|yellow\|off` | give the AI another color, or turn it off    |
| `new`                 | restart                                      |
| `help` (`?`)          | the full list                                |
| `quit` (`q`)          | leave the game (`Ctrl-D` also works)         |

`make re` rebuilds everything; `make debug` builds with AddressSanitizer and
UndefinedBehaviorSanitizer.

## Why bitboards

My chess engine stores its board as a `char[64]`, one letter per square. I
picked it because I could read a position at a glance, but every serious
engine uses bitboards instead, and I wanted to understand them before
rewriting a chess engine around them.

Connect Four is the right size to learn on: 42 cells fit in a single
`uint64_t`, the rules are tiny, and when something goes wrong I can print the
number in binary and check every bit by hand. The point of this project was
never to build the strongest possible AI, but to get comfortable with:

- laying out a board in bits so that the operations stay simple;
- shifts and ANDs to compare a cell with its neighbours, in every direction
  at once;
- XOR to switch sides without moving anything;
- carries, to make an addition do the work of a loop;
- walking through the set bits of a number with `__builtin_ctzll` and
  `x &= x - 1`.

## How I built it

AI helped me along the way: it explained the bit layout and the search, tested it against a reference solver, and
fixed a few bugs. The engine code is mine. I left the terminal
display to the AI entirely: drawing the board wasn't what I wanted to learn.

The steps, in order:

1. **The board in bits.** Two integers and a move counter.
2. **Dropping a piece.** At first a loop climbing the column, then a single
   addition (see [below](#an-addition-instead-of-a-loop)).
3. **Four in a row.** Shift, AND, shift again, once per direction.
4. **A perfect solver.** Minimax down to the last move: correct, but far too
   slow from an empty board.
5. **Speeding it up.** Alpha-beta, center columns first, and a cap on the
   best score still reachable. I also started a transposition table and put
   it aside for now, since I didn't understand it well enough.
6. **Depth and evaluation.** Stopping the search after 21 moves and
   estimating the position instead: imperfect in the opening, but it
   answers, and it becomes exact again near the end.
7. **The display**, left to AI.

## Bitboard tricks

### Two numbers for the whole position

```c
typedef struct s_bboard
{
	bb	cur;  // pieces of the player to move
	bb	all;  // all pieces
	int	turn; // number of moves played
}		t_bboard;
```

`bb` is a `uint64_t`. Cell `(column, row)` is bit `7 * column + row`. Rather
than one board per color, `cur` holds the pieces of whoever plays next and
`all` holds every piece. Red starts, so Red's pieces are `cur` on even turns
and `cur ^ all` on odd ones.

After a move, `cur ^= all` turns the opponent's pieces into `cur`: switching
sides is one XOR. And since the struct has no pointers, `copy = *board` is a
full copy, which is all the search needs to try a move and forget it.

### A seventh, always-empty row

Columns have 6 cells but take 7 bits. The extra bit on top stays at 0 forever.
It's what keeps the shifts honest: a piece in the top row shifted upwards lands
in that empty bit, not at the bottom of the next column, so no fake alignment
can wrap from one column to the next.

### An addition instead of a loop

The pieces of a column always fill it from the bottom, like `0000111`. Add the
column's bottom bit and the carry climbs through the 1s until it reaches the
first empty cell:

```
  0000111   (3 pieces)
+ 0000001
= 0001000   where the next piece lands
```

An AND with the column's 6 cells keeps just that bit. When the column is full,
the carry ends up in the empty top bit, the AND removes it, and
`landing_bit()` returns 0: an illegal move is detected without any test.
Replacing the loop with this made the AI about 25 % faster.

### Two shifts to find four in a row

Four aligned pieces are four bits with the same gap between them: 1 for a
column, 7 for a row, 8 and 6 for the two diagonals. For each gap:

```c
pairs = pieces & (pieces << step);     // pieces with a neighbour of mine
fours = pairs & (pairs << 2 * step);   // two pairs, one after the other
```

A non-empty `fours` means four in a row. The four gaps are a table (`g_dirs`
in `include/bitboards.h`), so the same two lines cover every direction.

### Code organization

```
board/   where a piece lands, playing it
game/    win detection, entry point
ai/      choosing a move
display/ drawing the board, reading commands
```

The engine doesn't depend on the display: the display only uses
`landing_bit()`, `play_move()`, `is_winning_move()` and `best_move()`. The
directions, the cell weights and the search order are `static const` tables
in the headers, and nothing is allocated while searching.

## The AI

```
best_move ──> minimax ──> eval
```

**Minimax, not negamax.** Red maximizes and Yellow minimizes, and every score
is read from Red's side: positive means good for Red, at every level of the
search. I find it easier to debug than negamax's sign flips.

**Faster wins are worth more.** A win scores `(43 - turn) / 2 × 1000`, so the
AI picks the quickest win, and drags out a loss as long as it can. The
`× 1000` puts every win above any evaluation, which stays under 276.
"Infinity" is `1000000`.

**Alpha-beta, center first.** Alpha-beta drops branches that can't change the
result, and it drops more of them when the best moves come first. In Connect
Four those are usually central, so columns are searched in the order
`3, 2, 4, 1, 5, 0, 6`: 4 to 13 times fewer positions to look at. Without
alpha-beta, five 28-piece positions weren't solved after 200 seconds; with
it, each one takes about a millisecond.

**A cap on the score.** If the player to move can't win right now, the best
they can hope for is a win on their next move. That gives an upper bound
before searching anything; when the caller already has as good elsewhere, the
position is skipped. Near the end of the game, it saves a third to a half of
the work.

**Evaluation.** When the search stops early, each piece counts for the number
of four-cell lines through its cell, from 3 in a corner to 13 in the middle,
and the score is Red's total minus Yellow's (`g_cell_weight` in
`include/bitboards.h`).

**Depth.** `DEPTH` (21, in `include/ai.h`) is how far the AI looks. With 20
pieces or more on the board, that reaches the last move, so the play is
perfect. `best_move()` first checks whether it can win immediately, because
inside `minimax()` only the opponent's wins are looked for.

## Strength

> These numbers come from test programs that AI wrote and ran for me.

**Time to answer**, with `DEPTH` 21, on random positions where no one can win
on the spot (10 per row, a single one for the empty board):

| Pieces on the board | Average | Worst              |
|---------------------|---------|--------------------|
| 0                   | 9.1 s   | 9.1 s              |
| 2                   | 10.4 s  | 24.9 s             |
| 4                   | 12.1 s  | 34.7 s             |
| 8                   | 29.4 s  | over 2 min (1/10)  |
| 12                  | 1.7 s   | 5.9 s              |
| 16                  | 0.25 s  | 1.3 s              |
| 20                  | 0.01 s  | 0.02 s             |

The opening is where it hurts: the search is at its deepest and alpha-beta
has the least to prune. From 12 pieces on, answers come within seconds.

**Quality of the moves**, against perfect play: every possible move of each
position was solved to the end, and the AI's choice was compared with the
best result available (win, draw or loss).

| Pieces on the board | Best result kept | Positions where a wrong move would cost |
|---------------------|------------------|-----------------------------------------|
| 14                  | 20 / 20          | 8 / 8                                   |
| 16                  | 20 / 20          | 8 / 8                                   |

With 20 pieces or more, the AI can't make a mistake. Before that, positions
take too long to solve exactly with this engine, so the opening hasn't been
checked.

## The display

Since this project is about bitboards, I handed the display over to AI and
only asked for something comfortable to play with.

Every move draws a fresh board in the middle of the terminal; scrolling up
shows the previous ones. When the terminal is tall enough, the grid has large
pieces made of the half-blocks `▄`, `█` and `▀`; otherwise it falls back to a
smaller one. A `▼` points at the last column played, and two lines sum up the
game:

```
Moves played: 4/42 — Red ● to move
   Last move: Yellow in column 3
```

## Project structure

```
include/                 bitboards.h (board, tables), ai.h, display.h
src/
├── board/               landing_bit, play_move
├── game/                is_winning_move, win_in_one, main
├── ai/                  best_move, minimax, eval
└── display/             rendering, commands, prompt, color choice
```

Change `DEPTH` in `include/ai.h` to make the AI think deeper or faster.

## Next steps

- **A transposition table**: the same position comes back through many move
  orders, and remembering it is the biggest speed-up left.
- **A time limit** with iterative deepening, so the opening never takes more
  than a few seconds.
- **Threat-based move ordering**, to search the dangerous moves first.
- **Solving the empty board**, for perfect play from the first move.
- **Linux**, by swapping `<libc.h>` for the standard headers.

After that, the plan is to bring what I learned here back to chess, with an
engine built on bitboards from the start.

## Resources

- [Solving Connect 4: how to build a perfect AI](http://blog.gamesolver.org/solving-connect-four/01-introduction/)
  by Pascal Pons: a step-by-step tutorial
- [Bitboards and Connect Four](https://github.com/denkspuren/BitboardC4/blob/master/BitboardDesign.md)
  by Dominikus Herzberg: the bit layout with the empty top row, and the
  shift-and-AND win test
- [John Tromp's Connect Four page](https://tromp.github.io/c4/c4.html): how
  the game was solved
- [Minimax](https://www.chessprogramming.org/Minimax) and
  [Alpha-Beta](https://www.chessprogramming.org/Alpha-Beta): the search
- [Algorithms Explained – minimax and alpha-beta pruning](https://www.youtube.com/watch?v=l-hh51ncgDI)
  by Sebastian Lague: the clearest way to see alpha-beta prune a tree
