/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimax.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 18:47:31 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 20:17:21 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ai.h"
#include "bitboards.h"

int	minimax(t_bboard *board, int alpha, int beta)
{
	t_bboard	copy_board;
	int			best;
	int			score;

	if (board->turn == 42)
		return (0);
	else if (win_in_one(board))
	{
		if (board->turn % 2)
			return (-((43 - board->turn) / 2 * 1000));
		return ((43 - board->turn) / 2 * 1000);
	}
	if (!(board->turn % 2))
	{
		best = -INF_SCORE;
		for (int i = 0; i < 7; i++)
		{
			if (!landing_bit(board->all, i))
				continue ;
			copy_board = *board;
			play_move(&copy_board, i);
			score = minimax(&copy_board, alpha, beta);
			best = score > best ? score : best;
			alpha = score > alpha ? score : alpha;
			if (beta <= alpha)
				break ;
		}
	}
	else
	{
		best = INF_SCORE;
		for (int i = 0; i < 7; i++)
		{
			if (!landing_bit(board->all, i))
				continue ;
			copy_board = *board;
			play_move(&copy_board, i);
			score = minimax(&copy_board, alpha, beta);
			best = score < best ? score : best;
			beta = score < beta ? score : beta;
			if (beta <= alpha)
				break ;
		}
	}
	return (best);
}
