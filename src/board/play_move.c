/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   play_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 17:21:57 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 18:36:30 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboards.h"

// Plays `col` for the player to move. Does nothing if the move is illegal.
void	play_move(t_bboard *board, int col)
{
	bb	new_bit;

	new_bit = landing_bit(board->all, col);
	if (!new_bit)
		return ;
	// switch sides first: cur becomes the opponent's pieces (old `all`)
	board->cur ^= board->all;
	board->all |= new_bit;
	board->turn++;
}
