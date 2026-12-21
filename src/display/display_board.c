#include "display.h"

/*
** Board rendering. The first player (Rouge) has the move when turn is even,
** so their pieces are `cur` on even turns and `cur ^ all` on odd turns.
*/

static void	print_cell(bb red, bb yellow, int bit)
{
	bb	mask;

	mask = (bb)1 << bit;
	if (red & mask)
		printf(CLR_RED "● " CLR_RST);
	else if (yellow & mask)
		printf(CLR_YEL "● " CLR_RST);
	else
		printf(CLR_DIM "· " CLR_RST);
}

/* After a win, the winner is the player who just moved (turn odd = Rouge). */
static void	print_status(const t_bboard *board, int won)
{
	printf("  Coups joués : %d/%d — ", board->turn, MAX_MOVES);
	if (won && board->turn % 2 == 1)
		printf(CLR_RED "Rouge ●" CLR_RST CLR_BOLD " gagne !" CLR_RST "\n\n");
	else if (won)
		printf(CLR_YEL "Jaune ●" CLR_RST CLR_BOLD " gagne !" CLR_RST "\n\n");
	else if (board->turn >= MAX_MOVES)
		printf(CLR_BOLD "match nul" CLR_RST "\n\n");
	else if (board->turn % 2 == 0)
		printf("au tour de " CLR_RED "Rouge ●" CLR_RST "\n\n");
	else
		printf("au tour de " CLR_YEL "Jaune ●" CLR_RST "\n\n");
}

void	display_board(const t_bboard *board, int won)
{
	bb	red;
	bb	yellow;

	red = (board->turn % 2 == 0) ? board->cur : board->cur ^ board->all;
	yellow = board->all ^ red;
	printf("\n    " CLR_BOLD "1 2 3 4 5 6 7" CLR_RST "\n");
	printf("  ┌───────────────┐\n");
	for (int row = HEIGHT - 1; row >= 0; row--)
	{
		printf("  │ ");
		for (int col = 0; col < 7; col++)
			print_cell(red, yellow, col * (HEIGHT + 1) + row);
		printf("│\n");
	}
	printf("  └───────────────┘\n");
	print_status(board, won);
}
