/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_resources.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 12:06:47 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 19:10:17 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	clean_coders(t_sim_data *sim)
{
	int	i;

	i = 0;
	while (i < sim->coders_ready)
	{
		pthread_mutex_destroy(&sim->coders[i].lock);
		i++;
	}
	free(sim->coders);
}

void	free_resources(t_sim_data *sim)
{
	free(sim->dongles);
	clean_coders(sim);
	if (sim->lock_ready)
		pthread_mutex_destroy(&sim->lock);
	if (sim->print_ready)
		pthread_mutex_destroy(&sim->print_lock);
	if (sim->table_ready)
	{
		pthread_cond_destroy(&sim->table_cond);
		pthread_mutex_destroy(&sim->table_lock);
	}
}
