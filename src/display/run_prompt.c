#include "display.h"
#include <unistd.h>

/*
** Read-eval loop. To add a command (e.g. "solve"), write a handler with the
** same signature as cmd_play and add one line to the table below.
*/

typedef int				(*t_handler)(t_session *s, char *arg);

typedef struct s_command
{
	const char			*name;
	const char			*alias;
	t_handler			run;
}						t_command;

static const t_command	g_commands[] = {{"play", "p", cmd_play}, {"undo", "u",
		cmd_undo}, {"new", "reset", cmd_new}, {"show", "d", cmd_show}, {"help",
		"?", cmd_help}, {"ai", "a", cmd_ai}, {"hint", "h", cmd_hint},
		{"vs", "versus", cmd_vs}, {NULL, NULL, NULL}};

// Stops the prompt.
static int	cmd_quit(t_session *s, char *arg)
{
	(void)s;
	(void)arg;
	return (0);
}

/* Strips leading and trailing whitespace in place. */
static char	*trim(char *str)
{
	size_t	len;

	while (isspace((unsigned char)*str))
		str++;
	len = strlen(str);
	while (len > 0 && isspace((unsigned char)str[len - 1]))
		str[--len] = '\0';
	return (str);
}

// Runs one input line: a move sequence or a command with its argument.
// Returns 0 to quit.
static int	execute_line(t_session *s, char *line)
{
	char	*arg;

	line = trim(line);
	if (*line == '\0')
		return (1);
	if (isdigit((unsigned char)*line))
		return (cmd_play(s, line));
	arg = line + strcspn(line, " \t");
	if (*arg)
		*arg++ = '\0';
	arg = trim(arg);
	if (!strcmp(line, "quit") || !strcmp(line, "q") || !strcmp(line, "exit"))
		return (cmd_quit(s, arg));
	for (int i = 0; g_commands[i].name; i++)
	{
		if (!strcmp(line, g_commands[i].name) || !strcmp(line,
				g_commands[i].alias))
			return (g_commands[i].run(s, arg));
	}
	display_msg(s, "Commande inconnue : %s (tape help)", line);
	display_board(s);
	return (1);
}

// Starts the game, then reads and runs lines until quit, Ctrl-D or the end
// of the game.
int	run_prompt(t_session *s)
{
	char	*line;
	size_t	cap;
	int		interactive;

	line = NULL;
	cap = 0;
	interactive = isatty(STDIN_FILENO);
	if (!start_game(s))
		return (0);
	while (1)
	{
		if (interactive)
		{
			printf("%*sp4> ", board_margin(), "");
			fflush(stdout);
		}
		if (getline(&line, &cap, stdin) < 0)
			break ;
		if (!execute_line(s, line))
			break ;
	}
	if (interactive)
		printf("\n");
	free(line);
	return (0);
}
