/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ai.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:58:35 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 23:12:56 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AI_H
# define AI_H

# include "bitboards.h"

// Starting value for best scores: worse than any real score (|score| <= 21)
# define INF_SCORE 1000000
# define DEPTH 21

// Columns to try, center first: good moves early make alpha-beta cut more
static const int	g_col_order[WIDTH] = {3, 2, 4, 1, 5, 0, 6};

int					minimax(t_bboard *board, int alpha, int beta, int depth);
int					best_move(t_bboard *board);
#endif
