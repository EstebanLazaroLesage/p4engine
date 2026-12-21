/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_winning_move.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 17:45:04 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 22:11:58 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboards.h"

// True if `pieces` holds 4 aligned bits, `step` apart.
// pairs marks each piece whose neighbour is also set,
// fours marks each pair followed by another pair 2 steps further.
static int	has_four_in_a_row(bb pieces, int step)
{
	bb	pairs;
	bb	fours;

	pairs = pieces & (pieces << step);
	fours = pairs & (pairs << 2 * step);
	return (fours != 0);
}

// True if the player to move wins by playing `col`. The board is not modified.
int	is_winning_move(t_bboard *board, int col)
{
	bb	new_bit;
	bb	pieces;

	pieces = board->cur;
	new_bit = landing_bit(board->all, col);
	if (!new_bit)
		return (0);
	pieces |= new_bit;
	for (int i = 0; i < NB_DIRS; i++)
	{
		if (has_four_in_a_row(pieces, g_dirs[i]))
			return (1);
	}
	return (0);
}

// True if the player to move can win with a single move.
int	win_in_one(t_bboard *board)
{
	for (int i = 0; i < 7; i++)
	{
		if (is_winning_move(board, i))
			return (1);
	}
	return (0);
}
