/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:58:47 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/22 10:44:41 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_coder(t_coder *c, int id, t_sim_data *data)
{
	memset(c, 0, sizeof(t_coder));
	c->id = id;
	c->compile_start = data->sim_start;
	c->data = data;
	if (pthread_mutex_init(&c->lock, NULL) != 0)
		return (2);
	return (0);
}

void	release_dongles(t_coder *c)
{
	pthread_mutex_lock(&c->lock);
	c->compile_count++;
	pthread_mutex_unlock(&c->lock);
	put_dongles(c);
}

void	coder_loop(t_coder *c)
{
	while (!stop_check(c->data) && !coder_done(c))
	{
		if (acquire_dongles(c) == STOP)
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
