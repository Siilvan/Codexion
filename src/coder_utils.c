/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 13:28:48 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/18 15:17:56 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	request_dongles(t_coder *c)
{
	long	key;

	if (c->data->conf.scheduler == FIFO)
		key = ms_now() - c->data->sim_start;
	else
		key = c->compile_start + c->data->conf.ttb;
	heap_push(c->l_dongle, (t_order){c->id, key});
	heap_push(c->h_dongle, (t_order){c->id, key});
}

t_status	try_dongles(t_coder *c, long now)
{
	if (stop_check(c->data))
		return (STOP);
	if (c->id != heap_peek(c->l_dongle) || c->id != heap_peek(c->h_dongle))
		return (BLOCKED);
	if (c->l_dongle->taken || c->h_dongle->taken)
		return (BLOCKED);
	if (now < c->l_dongle->use_from || now < c->h_dongle->use_from)
		return (BLOCKED);
	c->l_dongle->taken = 1;
	c->h_dongle->taken = 1;
	heap_pop(c->l_dongle);
	heap_pop(c->h_dongle);
	pthread_mutex_lock(&c->lock);
	c->compile_start = now;
	pthread_mutex_unlock(&c->lock);
	return (GOT);
}

void	lock_unlock_dongles(t_coder *c, int lock)
{
	if (lock)
	{
		pthread_mutex_lock(&c->l_dongle->lock);
		pthread_mutex_lock(&c->h_dongle->lock);
	}
	else
	{
		pthread_mutex_unlock(&c->l_dongle->lock);
		pthread_mutex_unlock(&c->h_dongle->lock);
	}
}

void	wait_dongle(t_coder *c, long time)
{
	struct timespec	ts;

	ts.tv_sec = time / 1000;
	ts.tv_nsec = (time % 1000) * 1000000;
	pthread_cond_timedwait(&c->l_dongle->cond, &c->l_dongle->lock, &ts);
}
