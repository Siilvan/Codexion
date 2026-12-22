/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 13:28:48 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/22 15:16:57 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_key(t_coder *c)
{
	long	key;

	pthread_mutex_lock(&c->data->lock);
	if (c->data->conf.scheduler == EDF)
	{
		pthread_mutex_lock(&c->lock);
		key = (c->compile_start + c->data->conf.ttb) * 2
			+ (c->compile_count > 0);
		pthread_mutex_unlock(&c->lock);
	}
	else
		key = c->data->ticket_nbr++;
	pthread_mutex_unlock(&c->data->lock);
	return (key);
}

void	wait_table(t_sim_data *sim, long time)
{
	struct timespec	ts;

	if (time <= 0)
		return ;
	ts.tv_sec = time / 1000;
	ts.tv_nsec = (time % 1000) * 1000000L;
	pthread_cond_timedwait(&sim->table_cond, &sim->table_lock, &ts);
}

int	coder_done(t_coder *c)
{
	int	done;

	pthread_mutex_lock(&c->lock);
	done = (c->compile_count >= c->data->conf.nocr);
	pthread_mutex_unlock(&c->lock);
	return (done);
}

long	start_delay(t_coder *c)
{
	long	slot;
	long	rank;
	long	last;
	int		n;

	n = c->data->conf.noc;
	if (n < 3 || n % 2 == 0)
		return (0);
	slot = c->data->conf.ttc + c->data->conf.dc;
	last = (long)(n - 1) * slot / 2;
	if (last * 10 >= (long)c->data->conf.ttb * 9)
		return (0);
	if (c->id % 2 == 0)
		rank = c->id / 2;
	else
		rank = (n + 1) / 2 + c->id / 2;
	return (rank * slot / 2);
}

void	take_dongles(t_coder *c, long now)
{
	heap_remove(c->l_dongle, c->id);
	heap_remove(c->h_dongle, c->id);
	c->l_dongle->taken = 1;
	c->h_dongle->taken = 1;
	pthread_mutex_lock(&c->lock);
	c->compile_start = now;
	pthread_mutex_unlock(&c->lock);
}
