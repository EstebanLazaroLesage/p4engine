/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitboards.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:28:23 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 19:35:18 by elazaro          ###   ########.fr       */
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

// Weight of each cell = number of 4-cell windows going through it.
// Indexed by bit number; one line per column (rows 0 to 5, then sentinel = 0).
# define NB_BITS 49

static const int	g_cell_weight[NB_BITS] = {
	3, 4,  5,  5,  4,  3, 0, // col 0
	4, 6,  8,  8,  6,  4, 0, // col 1
	5, 8,  11, 11, 8,  5, 0, // col 2
	7, 10, 13, 13, 10, 7, 0, // col 3
	5, 8,  11, 11, 8,  5, 0, // col 4
	4, 6,  8,  8,  6,  4, 0, // col 5
	3, 4,  5,  5,  4,  3, 0, // col 6
};

// cur: pieces of the player to play, all: all pieces
typedef struct s_bboard
{
	bb				cur;
	bb				all;
	int turn; // number of moves played
}					t_bboard;

bb					landing_bit(bb all, int col);
void				play_move(t_bboard *board, int col);
int					win_in_one(t_bboard *board);
int					is_winning_move(t_bboard *board, int col);

#endif
