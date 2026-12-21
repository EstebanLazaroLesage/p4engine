/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   landing_bit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:48:25 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 20:29:36 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboards.h"

// Bit of the cell where a piece dropped in `col` would land.
// Returns 0 if the column is full or out of range.
bb	landing_bit(bb all, int col)
{
	bb	column;

	if (col < 0 || col > 6)
		return ((bb)0);
	column = (bb)0x3F << (7 * col);
	return ((all + ((bb)1 << (7 * col))) & column);
}
