#include "display.h"

// ./p4engine [red | yellow]: the human plays this color, the AI the other
int	main(int argc, char **argv)
{
	t_session	session;
	int			human_side;

	human_side = choose_side(argc, argv);
	if (human_side == SIDE_EOF)
	{
		printf("\n");
		return (0);
	}
	if (argc > 2 || human_side == SIDE_INVALID)
	{
		fprintf(stderr, "usage: %s [red | yellow]\n", argv[0]);
		return (1);
	}
	memset(&session, 0, sizeof(session));
	session.ai_side = (human_side == SIDE_RED) ? SIDE_YELLOW : SIDE_RED;
	return (run_prompt(&session));
}
