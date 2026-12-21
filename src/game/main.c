/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:42:15 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 16:49:22 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

// ./power_four [rouge | jaune]: the human plays this color, the AI the other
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
		fprintf(stderr, "usage: %s [rouge | jaune]\n", argv[0]);
		return (1);
	}
	memset(&session, 0, sizeof(session));
	session.ai_side = (human_side == SIDE_ROUGE) ? SIDE_JAUNE : SIDE_ROUGE;
	return (run_prompt(&session));
}
