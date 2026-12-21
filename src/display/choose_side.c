#include "display.h"

/*
** Side played by the human, chosen like in vogga0:
**   ./power_four rouge | jaune   picks it directly
**   ./power_four                 asks for it
** Returns SIDE_ROUGE or SIDE_JAUNE, SIDE_INVALID for an unknown argument,
** SIDE_EOF on Ctrl-D.
*/

// Asks again until the answer is valid.
static int	ask_side(void)
{
	char	*line;
	size_t	cap;
	ssize_t	len;
	int		side;

	line = NULL;
	cap = 0;
	side = SIDE_INVALID;
	while (side == SIDE_INVALID)
	{
		printf("Quelle couleur veux-tu jouer ? (r = rouge, j = jaune) : ");
		fflush(stdout);
		len = getline(&line, &cap, stdin);
		if (len < 0)
		{
			side = SIDE_EOF;
			break ;
		}
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		if (!strcmp(line, "r") || !strcmp(line, "rouge"))
			side = SIDE_ROUGE;
		else if (!strcmp(line, "j") || !strcmp(line, "jaune"))
			side = SIDE_JAUNE;
	}
	free(line);
	return (side);
}

// Side from the command line, or asked for when there is no argument.
int	choose_side(int argc, char **argv)
{
	if (argc < 2)
		return (ask_side());
	if (!strcmp(argv[1], "rouge"))
		return (SIDE_ROUGE);
	if (!strcmp(argv[1], "jaune"))
		return (SIDE_JAUNE);
	return (SIDE_INVALID);
}
