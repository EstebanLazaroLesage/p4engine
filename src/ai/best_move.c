/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   best_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:54:55 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 22:59:15 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ai.h"
#include "bitboards.h"

// Column the AI plays for the side to move: an immediate win if there is
// one, otherwise the column with the best minimax score. -1 if none.
int	best_move(t_bboard *board)
{
	t_bboard	copy_board;
	int			best;
	int			cur_eval;
	int			red_plays;
	int			chosen;
	int			i;

	red_plays = !(board->turn % 2);
	best = red_plays ? -INF_SCORE : INF_SCORE;
	for (int i = 0; i < 7; i++)
	{
		if (is_winning_move(board, i))
			return (i);
	}
	chosen = -1;
	for (int k = 0; k < 7; k++)
	{
		i = g_col_order[k];
		if (!landing_bit(board->all, i))
			continue ;
		copy_board = *board;
		play_move(&copy_board, i);
		if (red_plays)
			cur_eval = minimax(&copy_board, best, INF_SCORE, DEPTH);
		else
			cur_eval = minimax(&copy_board, -INF_SCORE, best, DEPTH);
		if ((red_plays && cur_eval > best) || (!red_plays && cur_eval < best))
		{
			best = cur_eval;
			chosen = i;
		}
	}
	return (chosen);
}
