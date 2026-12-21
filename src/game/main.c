/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:42:15 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/21 16:49:22 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

int	main(void)
{
	t_session	session;

	memset(&session, 0, sizeof(session));
	return (run_prompt(&session));
}
