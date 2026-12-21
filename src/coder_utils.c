/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 13:28:48 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 18:51:27 by sgroenve         ###   ########.fr       */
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
		key = c->compile_start + c->data->conf.ttb;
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

	ts.tv_sec = time / 1000;
	ts.tv_nsec = (time % 1000) * 1000000;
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
