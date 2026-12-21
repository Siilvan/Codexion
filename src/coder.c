/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:58:47 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 12:33:29 by sgroenve         ###   ########.fr       */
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

t_status	waiting(t_coder *c)
{
	t_status	status;
	long		now;

	while (1)
	{
		lock_unlock_dongles(c, 1);
		now = ms_now();
		status = try_dongles(c, now);
		if (status == STOP || status == GOT)
		{
			lock_unlock_dongles(c, 0);
			return (status);
		}
		pthread_mutex_unlock(&c->h_dongle->lock);
		wait_dongle(c, now + 1);
		pthread_mutex_unlock(&c->l_dongle->lock);
	}
}

void	release_dongles(t_coder *c)
{
	long	now;

	lock_unlock_dongles(c, 1);
	now = ms_now();
	pthread_mutex_lock(&c->lock);
	c->compile_count++;
	pthread_mutex_unlock(&c->lock);
	c->l_dongle->taken = 0;
	c->h_dongle->taken = 0;
	c->l_dongle->use_from = now + c->data->conf.dc;
	c->h_dongle->use_from = now + c->data->conf.dc;
	pthread_cond_broadcast(&c->l_dongle->cond);
	pthread_cond_broadcast(&c->h_dongle->cond);
	lock_unlock_dongles(c, 0);
}

void	coder_loop(t_coder *c)
{
	t_status	status;

	while (!stop_check(c->data))
	{
		request_dongles(c);
		status = waiting(c);
		if (status == STOP)
			return ;
		log_message(c->data, c, "has taken a dongle", 0);
		log_message(c->data, c, "has taken a dongle", 0);
		log_message(c->data, c, "is compiling", 0);
		sleep_slices(c->data, c->data->conf.ttc);
		release_dongles(c);
		log_message(c->data, c, "is debugging", 0);
		sleep_slices(c->data, c->data->conf.ttd);
		log_message(c->data, c, "is refactoring", 0);
		sleep_slices(c->data, c->data->conf.ttr);
	}
}

void	*coder_wrapper(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->data->conf.noc == 1)
	{
		log_message(coder->data, coder, "has taken a dongle", 0);
		while (!stop_check(coder->data))
			sleep_slices(coder->data, 2000);
		return (NULL);
	}
	coder_loop(coder);
	return (NULL);
}
