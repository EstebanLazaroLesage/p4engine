/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitboards.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:28:23 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 16:43:26 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITBOARDS_H
# define BITBOARDS_H
# define WITDTH 7
# define HEIGHT 6
# include <libc.h>
# include <stdint.h>
typedef uint64_t	bb;

// cur: pieces of the player to play, all: all pieces
typedef struct s_bboard
{
	bb				cur;
	bb				all;
	int				turn;
}					t_bboard;

#endif
