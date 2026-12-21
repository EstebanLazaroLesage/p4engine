/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   best_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:54:55 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 20:22:35 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ai.h"
#include "bitboards.h"

int	best_move(t_bboard *board)
{
	t_bboard	copy_board;
	int			best;
	int			cur_eval;
	int			red_plays;
	int			chosen;

	red_plays = !(board->turn % 2);
	best = red_plays ? -INF_SCORE : INF_SCORE;
	for (int i = 0; i < 7; i++)
	{
		if (is_winning_move(board, i))
			return (i);
	}
	chosen = -1;
	for (int i = 0; i < 7; i++)
	{
		if (!landing_bit(board->all, i))
			continue ;
		copy_board = *board;
		play_move(&copy_board, i);
		if (red_plays)
			cur_eval = minimax(&copy_board, best, INF_SCORE);
		else
			cur_eval = minimax(&copy_board, -INF_SCORE, best);
		if ((red_plays && cur_eval > best) || (!red_plays && cur_eval < best))
		{
			best = cur_eval;
			chosen = i;
		}
	}
	return (chosen);
}
