/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimax.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 18:47:31 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 22:59:54 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ai.h"
#include "bitboards.h"

// Heuristic score from Rouge's point of view: sum of the cell weights of
// Rouge's pieces minus those of Jaune's.
static int	eval(t_bboard *board)
{
	int	count;
	bb	red;
	bb	yellow;

	red = board->cur;
	yellow = board->cur ^ board->all;
	if (board->turn % 2)
	{
		red = board->cur ^ board->all;
		yellow = board->cur;
	}
	count = 0;
	while (red != 0)
	{
		count += g_cell_weight[__builtin_ctzll(red)];
		red &= red - 1;
	}
	while (yellow != 0)
	{
		count -= g_cell_weight[__builtin_ctzll(yellow)];
		yellow &= yellow - 1;
	}
	return (count);
}

// Score of the position from Rouge's point of view (Rouge maximizes, Jaune
// minimizes), searched `depth` moves ahead with alpha-beta pruning.
// Wins score higher the sooner they come; at depth 0, falls back to eval.
int	minimax(t_bboard *board, int alpha, int beta, int depth)
{
	t_bboard	copy_board;
	int			best;
	int			score;
	int			i;
	int			bound;

	if (board->turn == 42)
		return (0);
	if (win_in_one(board))
	{
		if (board->turn % 2)
			return (-((43 - board->turn) / 2) * 1000);
		return (((43 - board->turn) / 2) * 1000);
	}
	if (!depth)
		return (eval(board));
	bound = (41 - board->turn) / 2 * 1000;
	if (!(board->turn % 2))
	{
		if (beta > bound)
		{
			beta = bound;
			if (beta <= alpha)
				return (beta);
		}
		best = -INF_SCORE;
		for (int k = 0; k < 7; k++)
		{
			i = g_col_order[k];
			if (!landing_bit(board->all, i))
				continue ;
			copy_board = *board;
			play_move(&copy_board, i);
			score = minimax(&copy_board, alpha, beta, depth - 1);
			best = score > best ? score : best;
			alpha = score > alpha ? score : alpha;
			if (beta <= alpha)
				break ;
		}
	}
	else
	{
		best = INF_SCORE;
		if (alpha < -bound)
		{
			alpha = -bound;
			if (beta <= alpha)
				return (alpha);
		}
		for (int k = 0; k < 7; k++)
		{
			i = g_col_order[k];
			if (!landing_bit(board->all, i))
				continue ;
			copy_board = *board;
			play_move(&copy_board, i);
			score = minimax(&copy_board, alpha, beta, depth - 1);
			best = score < best ? score : best;
			beta = score < beta ? score : beta;
			if (beta <= alpha)
				break ;
		}
	}
	return (best);
}
