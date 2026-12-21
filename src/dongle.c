/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:14:06 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 19:10:09 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_dongle(t_dongle *d, int id, t_sim_data *data)
{
	d->id = id;
	d->taken = 0;
	d->count = 0;
	d->use_from = data->sim_start;
	d->data = data;
	return (0);
}

void	heap_remove(t_dongle *d, int id)
{
	if (d->count == 2 && d->orders[1].coder_id == id)
		d->count--;
	else if (d->count > 0 && d->orders[0].coder_id == id)
		heap_pop(d);
}

void	put_dongles(t_coder *c)
{
	long	now;

	pthread_mutex_lock(&c->data->table_lock);
	now = ms_now();
	c->l_dongle->taken = 0;
	c->h_dongle->taken = 0;
	c->l_dongle->use_from = now + c->data->conf.dc;
	c->h_dongle->use_from = now + c->data->conf.dc;
	pthread_cond_broadcast(&c->data->table_cond);
	pthread_mutex_unlock(&c->data->table_lock);
}
