/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arbiter.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 18:02:35 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 18:55:39 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	dongle_ready(t_dongle *d, long now)
{
	return (!d->taken && now >= d->use_from);
}

static int	outranked(t_coder *c, t_dongle *d, long now)
{
	int			head;
	t_coder		*h;
	t_dongle	*other;

	head = heap_peek(d);
	if (head < 0 || head == c->id)
		return (0);
	h = &c->data->coders[head];
	other = h->l_dongle;
	if (other == d)
		other = h->h_dongle;
	return (dongle_ready(other, now) && heap_peek(other) == head);
}

static int	can_start(t_coder *c, long now)
{
	if (!dongle_ready(c->l_dongle, now) || !dongle_ready(c->h_dongle, now))
		return (0);
	if (outranked(c, c->l_dongle, now) || outranked(c, c->h_dongle, now))
		return (0);
	return (1);
}

static void	take_dongles(t_coder *c, long now)
{
	heap_remove(c->l_dongle, c->id);
	heap_remove(c->h_dongle, c->id);
	c->l_dongle->taken = 1;
	c->h_dongle->taken = 1;
	pthread_mutex_lock(&c->lock);
	c->compile_start = now;
	pthread_mutex_unlock(&c->lock);
}

t_status	acquire_dongles(t_coder *c)
{
	long	key;
	long	now;

	key = get_key(c);
	pthread_mutex_lock(&c->data->table_lock);
	heap_push(c->l_dongle, (t_order){c->id, key});
	heap_push(c->h_dongle, (t_order){c->id, key});
	while (!stop_check(c->data))
	{
		now = ms_now();
		if (can_start(c, now))
		{
			take_dongles(c, now);
			pthread_mutex_unlock(&c->data->table_lock);
			return (GOT);
		}
		wait_table(c->data, now + 1);
	}
	pthread_mutex_unlock(&c->data->table_lock);
	return (STOP);
}
