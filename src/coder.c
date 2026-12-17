/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:58:47 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/17 16:46:42 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_coder(t_coder *c, int id, t_sim_data *data)
{
	c->id = id;
	c->compile_start = data->sim_start;
	c->compile_count = 0;
	c->data = data;
	if (pthread_mutex_init(&c->lock, NULL) != 0)
		return (2);
	return (0);
}
