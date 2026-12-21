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

#include "bitboards.h"

int	main(void)
{
	t_bboard	*board;

	board = malloc(sizeof(t_bboard));
	if (!board)
		return (1);
	bzero(board, sizeof(t_bboard));
	printf("%llu, %llu, %d", board->all, board->cur, board->turn);
	return (0);
}
