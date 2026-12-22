/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 10:39:14 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/22 11:24:26 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	set_start_times(t_sim_data *sim)
{
	int	i;

	i = 0;
	sim->sim_start = ms_now();
	while (i < sim->conf.noc)
	{
		sim->coders[i].compile_start = sim->sim_start;
		sim->coders[i].not_before = sim->sim_start
			+ start_delay(&sim->coders[i]);
		i++;
	}
}

int	start_threads(t_sim_data *sim, t_errors *errs)
{
	int			i;

	set_start_times(sim);
	i = 0;
	while (i < sim->conf.noc)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_wrapper, &sim->coders[i]) != 0)
		{
			add_error(errs, THREAD_CREATE, THREAD, 0);
			wake_coders(sim);
			return (1);
		}
		sim->coders_started++;
		i++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_wrapper, sim) != 0)
	{
		add_error(errs, THREAD_CREATE, THREAD, 0);
		wake_coders(sim);
		return (1);
	}
	sim->monitor_started = 1;
	return (0);
}

void	join_threads(t_sim_data *sim)
{
	int	i;

	i = 0;
	while (i < sim->coders_started)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	if (sim->monitor_started)
		pthread_join(sim->monitor, NULL);
}
