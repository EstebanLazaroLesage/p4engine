#ifndef DISPLAY_H
# define DISPLAY_H

# include "ai.h"
# include "bitboards.h"
# include <ctype.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <time.h>

# define MAX_MOVES 42

// Sides, numbered like ai_side (0 = no AI)
# define SIDE_EOF -1
# define SIDE_INVALID 0
# define SIDE_ROUGE 1
# define SIDE_JAUNE 2

# define CLR_RED "\033[1;31m"
# define CLR_YEL "\033[1;33m"
# define CLR_DIM "\033[2m"
# define CLR_BOLD "\033[1m"
# define CLR_RST "\033[0m"

/*
** Interactive session: the current position plus every previous position,
** so that moves can be undone. history[k] is the position when turn == k.
*/
typedef struct s_session
{
	t_bboard	board;
	t_bboard	history[MAX_MOVES + 1];
	int won;     // 1 once the last move made 4 in a row
	int ai_side; // 0: no AI, 1: AI plays Rouge, 2: AI plays Jaune
	char		msg[512]; // shown under the board at the next redraw
}				t_session;

/* display/display_board.c */
void			display_board(t_session *s);
void			display_msg(t_session *s, const char *fmt, ...)
				__attribute__((format(printf, 2, 3)));
void			display_note(const char *fmt, ...)
				__attribute__((format(printf, 1, 2)));
void			display_block(const char *text);
int				board_margin(void);

/* display/commands.c */
int				cmd_play(t_session *s, char *arg);
int				cmd_undo(t_session *s, char *arg);
int				cmd_new(t_session *s, char *arg);
int				cmd_show(t_session *s, char *arg);
int				cmd_help(t_session *s, char *arg);
int				cmd_ai(t_session *s, char *arg);
int				cmd_hint(t_session *s, char *arg);
int				cmd_vs(t_session *s, char *arg);
int				start_game(t_session *s);

/* display/choose_side.c */
int				choose_side(int argc, char **argv);

/* display/run_prompt.c */
int				run_prompt(t_session *s);

#endif
