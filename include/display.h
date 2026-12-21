#ifndef DISPLAY_H
# define DISPLAY_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <ctype.h>
# include "bitboards.h"

# define MAX_MOVES	42

# define CLR_RED	"\033[1;31m"
# define CLR_YEL	"\033[1;33m"
# define CLR_DIM	"\033[2m"
# define CLR_BOLD	"\033[1m"
# define CLR_RST	"\033[0m"

/*
** Interactive session: the current position plus every previous position,
** so that moves can be undone. history[k] is the position when turn == k.
*/
typedef struct s_session
{
	t_bboard	board;
	t_bboard	history[MAX_MOVES + 1];
}				t_session;

/* display/display_board.c */
void	display_board(const t_bboard *board);

/* display/commands.c */
int		cmd_play(t_session *s, char *arg);
int		cmd_undo(t_session *s, char *arg);
int		cmd_new(t_session *s, char *arg);
int		cmd_show(t_session *s, char *arg);
int		cmd_help(t_session *s, char *arg);

/* display/run_prompt.c */
int		run_prompt(t_session *s);

#endif
