#include "display.h"

/*
** Command handlers. Each one receives the session and the text after the
** command name (possibly empty) and returns 1 to keep the prompt running,
** 0 to quit.
*/

// True if `seq` only holds columns 1 to 7 and spaces; else sets an error.
static int	check_sequence(t_session *s, const char *seq)
{
	if (*seq == '\0')
	{
		display_msg(s, "Missing moves: play 4453");
		return (0);
	}
	for (; *seq; seq++)
	{
		if ((*seq < '1' || *seq > '7') && !isspace((unsigned char)*seq))
		{
			display_msg(s, "Invalid character '%c': columns go from 1 to 7",
				*seq);
			return (0);
		}
	}
	return (1);
}

// True once a move has won or the board is full.
static int	game_over(const t_session *s)
{
	return (s->won || s->board.turn >= MAX_MOVES);
}

/* True if the AI is enabled and has the move (Rouge on even turns). */
static int	ai_to_move(const t_session *s)
{
	return (s->ai_side && s->board.turn % 2 == s->ai_side - 1);
}

/* Plays `col` for the side to move and records it. 0 if the column is full. */
static int	apply_move(t_session *s, int col)
{
	if (!landing_bit(s->board.all, col))
		return (0);
	s->won = is_winning_move(&s->board, col);
	s->history[s->board.turn] = s->board;
	play_move(&s->board, col);
	return (1);
}

/* Shows the board, then asks best_move for the side to move and plays it. */
static void	ai_play(t_session *s)
{
	clock_t	start;
	int		col;

	// show the position first (with the human's move) while the AI thinks
	display_board(s);
	display_note("The AI is thinking...");
	start = clock();
	col = best_move(&s->board);
	if (col < 0)
		return ;
	apply_move(s, col);
	display_msg(s, "The AI plays column %d (%.2f s)", col + 1,
		(double)(clock() - start) / CLOCKS_PER_SEC);
}

/*
** Common ending of every command that changes the position: lets the AI
** answer if it has the move, shows the board, and quits if the game is over.
*/
static int	end_turn(t_session *s)
{
	if (!game_over(s) && ai_to_move(s))
		ai_play(s);
	display_board(s);
	if (!game_over(s))
		return (1);
	display_note("Game over.");
	return (0);
}

/*
** Plays one column ('1'..'7') or a whole sequence such as "4453".
** In versus mode, the AI answers after each move of the sequence.
** Stops at the first illegal move or when the game ends.
*/
int	cmd_play(t_session *s, char *arg)
{
	if (!check_sequence(s, arg))
		return (end_turn(s));
	if (ai_to_move(s))
	{
		display_msg(s, "It is the AI's turn: type ai");
		return (end_turn(s));
	}
	for (; *arg && !game_over(s); arg++)
	{
		if (isspace((unsigned char)*arg))
			continue ;
		if (!apply_move(s, *arg - '1'))
		{
			display_msg(s, "Illegal move: column %c is full", *arg);
			break ;
		}
		if (!game_over(s) && ai_to_move(s))
			ai_play(s);
	}
	arg += strspn(arg, " \t");
	if (game_over(s) && *arg)
		display_msg(s, "Moves ignored after the end of the game: %s", arg);
	return (end_turn(s));
}

/* First screen of the game: the AI opens if it plays Rouge. */
int	start_game(t_session *s)
{
	return (end_turn(s));
}

/* Makes the AI play one move for the side to move. */
int	cmd_ai(t_session *s, char *arg)
{
	(void)arg;
	ai_play(s);
	return (end_turn(s));
}

/* Shows the move the AI would play, without playing it. */
int	cmd_hint(t_session *s, char *arg)
{
	clock_t	start;
	int		col;

	(void)arg;
	if (game_over(s))
		return (end_turn(s));
	display_note("The AI is thinking...");
	start = clock();
	col = best_move(&s->board);
	display_msg(s, "Hint: column %d (%.2f s)", col + 1,
		(double)(clock() - start) / CLOCKS_PER_SEC);
	display_board(s);
	return (1);
}

/* vs red | vs yellow | vs off: chooses which side the AI plays. */
int	cmd_vs(t_session *s, char *arg)
{
	if (!strcmp(arg, "red") || !strcmp(arg, "r") || !strcmp(arg, "1")
		|| !strcmp(arg, "rouge"))
		s->ai_side = 1;
	else if (!strcmp(arg, "yellow") || !strcmp(arg, "y") || !strcmp(arg, "2")
		|| !strcmp(arg, "jaune") || !strcmp(arg, "j"))
		s->ai_side = 2;
	else if (!strcmp(arg, "off") || !strcmp(arg, "0"))
		s->ai_side = 0;
	else
	{
		display_msg(s, "Usage: vs red | vs yellow | vs off");
		return (end_turn(s));
	}
	if (s->ai_side == 0)
		display_msg(s, "Two-player mode");
	else
		display_msg(s, "The AI plays %s", s->ai_side == 1 ? "Red" : "Yellow");
	return (end_turn(s));
}

/* In versus mode, also undoes the AI's answer so the human has the move. */
int	cmd_undo(t_session *s, char *arg)
{
	(void)arg;
	if (s->board.turn == 0)
	{
		display_msg(s, "Nothing to undo");
		return (end_turn(s));
	}
	s->board = s->history[s->board.turn - 1];
	if (ai_to_move(s) && s->board.turn > 0)
		s->board = s->history[s->board.turn - 1];
	return (end_turn(s));
}

/* New game; the versus setting is kept. */
int	cmd_new(t_session *s, char *arg)
{
	int	ai_side;

	(void)arg;
	ai_side = s->ai_side;
	memset(s, 0, sizeof(*s));
	s->ai_side = ai_side;
	return (end_turn(s));
}

// Redraws the board.
int	cmd_show(t_session *s, char *arg)
{
	(void)arg;
	display_board(s);
	return (1);
}

// Prints the list of commands.
int	cmd_help(t_session *s, char *arg)
{
	(void)s;
	(void)arg;
	display_block("\nCommands:\n"
		"  4, 4453, 4 4 5 3    play a column or a sequence (columns 1 to 7)\n"
		"  play <moves>        same\n"
		"  ai    (a)           let the AI play the next move\n"
		"  hint  (h)           ask the AI for a move without playing it\n"
		"  vs red|yellow|off   the AI plays this color automatically\n"
		"  undo  (u)           take back the last move (and the AI's answer)\n"
		"  new   (reset)       new game\n"
		"  show  (d)           redraw the board\n"
		"  help  (?)           this help\n"
		"  quit  (q, exit)     quit (or Ctrl-D)\n\n"
		"The AI can be slow early in the game.\n\n");
	return (1);
}
