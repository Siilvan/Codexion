/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:01:14 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/18 15:01:09 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	ms_now(void)
{
	long long		ms;
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (0);
	ms = (long long)tv.tv_sec * 1000LL + (long long)tv.tv_usec / 1000LL;
	return ((long)ms);
}

int	stop_check(t_sim_data *sim)
{
	int	res;

	pthread_mutex_lock(&sim->lock);
	res = sim->stop_sim;
	pthread_mutex_unlock(&sim->lock);
	return (res);
}

void	stop_set(t_sim_data *sim)
{
	pthread_mutex_lock(&sim->lock);
	sim->stop_sim = 1;
	pthread_mutex_unlock(&sim->lock);
}

void	log_message(t_sim_data *sim, t_coder *coder, char *msg, int burnout)
{
	pthread_mutex_lock(&sim->print_lock);
	if (!burnout && stop_check(sim))
	{
		pthread_mutex_unlock(&sim->print_lock);
		return ;
	}
	printf("%ld %d %s\n", ms_now() - sim->sim_start, coder->id + 1, msg);
	pthread_mutex_unlock(&sim->print_lock);
}

void	sleep_slices(t_sim_data *sim, long duration)
{
	long	end;
	long	now;

	end = ms_now() + duration;
	while (1)
	{
		now = ms_now();
		if (stop_check(sim))
			return ;
		if (now >= end)
			return ;
		usleep(1000);
	}
}
