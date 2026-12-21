/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   landing_bit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:48:25 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 18:36:37 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboards.h"

// Bit of the cell where a piece dropped in `col` would land.
// Returns 0 if the column is full or out of range.
bb	landing_bit(bb all, int col)
{
	bb	new_bit;
	int	i;

	if (!(col >= 0 && col <= 6))
		return ((bb)0);
	i = 0;
	new_bit = (bb)1 << (7 * col);
	// climb the column until an empty cell is found
	while (i < 6 && (all & new_bit))
	{
		i++;
		new_bit = (bb)1 << (7 * col + i);
	}
	if (i == 6)
		return ((bb)0);
	return (new_bit);
}
