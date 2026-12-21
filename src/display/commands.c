#include "display.h"

/*
** Command handlers. Each one receives the session and the text after the
** command name (possibly empty) and returns 1 to keep the prompt running,
** 0 to quit.
*/

static int	check_sequence(const char *seq)
{
	if (*seq == '\0')
	{
		printf("Il manque les coups : play 4453\n");
		return (0);
	}
	for (; *seq; seq++)
	{
		if ((*seq < '1' || *seq > '7') && !isspace((unsigned char)*seq))
		{
			printf("Caractère invalide '%c' : les colonnes vont de 1 à 7\n",
				*seq);
			return (0);
		}
	}
	return (1);
}

/* Plays one column ('1'..'7') or a whole sequence such as "4453". */
int	cmd_play(t_session *s, char *arg)
{
	int	turn;

	if (!check_sequence(arg))
		return (1);
	for (; *arg; arg++)
	{
		if (isspace((unsigned char)*arg))
			continue ;
		turn = s->board.turn;
		s->history[turn] = s->board;
		play_move(&s->board, *arg - '1');
		if (s->board.turn == turn)
		{
			printf("Coup impossible : la colonne %c est pleine\n", *arg);
			break ;
		}
	}
	display_board(&s->board);
	return (1);
}

int	cmd_undo(t_session *s, char *arg)
{
	(void)arg;
	if (s->board.turn == 0)
		printf("Rien à annuler\n");
	else
	{
		s->board = s->history[s->board.turn - 1];
		display_board(&s->board);
	}
	return (1);
}

int	cmd_new(t_session *s, char *arg)
{
	(void)arg;
	memset(s, 0, sizeof(*s));
	display_board(&s->board);
	return (1);
}

int	cmd_show(t_session *s, char *arg)
{
	(void)arg;
	display_board(&s->board);
	return (1);
}

int	cmd_help(t_session *s, char *arg)
{
	(void)s;
	(void)arg;
	printf("\nCommandes :\n"
		"  4, 4453, 4 4 5 3   jouer une colonne ou une séquence (colonnes 1 à 7)\n"
		"  play <coups>       idem\n"
		"  undo  (u)          annuler le dernier coup\n"
		"  new   (reset)      nouvelle partie\n"
		"  show  (d)          réafficher le plateau\n"
		"  help  (?)          cette aide\n"
		"  quit  (q, exit)    quitter (ou Ctrl-D)\n\n");
	return (1);
}
