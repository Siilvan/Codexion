/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 09:50:36 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 18:51:47 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_coder_status	check_coder(t_sim_data *sim, t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	if (coder->compile_count >= sim->conf.nocr)
	{
		pthread_mutex_unlock(&coder->lock);
		return (DONE);
	}
	if (ms_now() - coder->compile_start >= sim->conf.ttb)
	{
		pthread_mutex_unlock(&coder->lock);
		stop_set(sim);
		log_message(sim, coder, "burned out", 1);
		return (BURNT);
	}
	pthread_mutex_unlock(&coder->lock);
	return (NOTHING);
}

int	wake_coders(t_sim_data *sim)
{
	stop_set(sim);
	pthread_mutex_lock(&sim->table_lock);
	pthread_cond_broadcast(&sim->table_cond);
	pthread_mutex_unlock(&sim->table_lock);
	return (0);
}

int	monitor_loop(t_sim_data *sim)
{
	int				i;
	int				met_required;
	t_coder_status	status;

	while (1)
	{
		i = 0;
		met_required = 0;
		while (i < sim->conf.noc)
		{
			status = check_coder(sim, &sim->coders[i]);
			if (status == BURNT)
				return (wake_coders(sim));
			else if (status == DONE)
				met_required++;
			i++;
		}
		if (met_required == sim->conf.noc)
			return (wake_coders(sim));
		usleep(1000);
	}
}

void	*monitor_wrapper(void *arg)
{
	t_sim_data	*sim;

	sim = (t_sim_data *)arg;
	monitor_loop(sim);
	return (NULL);
}
