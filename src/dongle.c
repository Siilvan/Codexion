/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:14:06 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 18:02:50 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_dongle(t_dongle *d, int id, t_sim_data *data)
{
	d->id = id;
	d->taken = 0;
	d->count = 0;
	d->next_ticket = 0;
	d->use_from = data->sim_start;
	d->data = data;
	if (pthread_cond_init(&d->cond, NULL) != 0)
		return (3);
	if (pthread_mutex_init(&d->lock, NULL) != 0)
	{
		pthread_cond_destroy(&d->cond);
		return (2);
	}
	return (0);
}

void	release_dongle(t_dongle *d, long cooldown)
{
	pthread_mutex_lock(&d->lock);
	d->taken = 0;
	d->use_from = ms_now() + cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->lock);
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
