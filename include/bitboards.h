/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitboards.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:28:23 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 18:34:40 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITBOARDS_H
# define BITBOARDS_H
# define WIDTH 7
# define HEIGHT 6
# include <libc.h>
# include <stdint.h>

// One bit per cell: bit = 7 * col + row, row 6 is an always-empty sentinel
typedef uint64_t	bb;

// alignment step of each direction (pairs: step, fours: 2 * step)
# define NB_DIRS 4

static const int	g_dirs[NB_DIRS] = {
	1, // vertical
	7, // horizontal
	8, // diagonal going up-right
	6, // diagonal going down-right
};

// cur: pieces of the player to play, all: all pieces
typedef struct s_bboard
{
	bb				cur;
	bb				all;
	int				turn;	// number of moves played
}					t_bboard;

bb					landing_bit(bb all, int col);
void				play_move(t_bboard *board, int col);
int					is_winning_move(t_bboard *board, int col);

#endif
