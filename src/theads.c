/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   theads.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 10:39:14 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 10:45:05 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	thread_creation(t_sim_data *sim)
{
	int	i;
	pthread_t *threads;

	i = 0;
	threads = malloc(sizeof(pthread_t) * sim->conf.noc);
	if (!threads)
		return (1);
	while (i < sim->conf.noc)
	{
		pthread_create(&threads[i], NULL, coder_wrapper, &sim->coders[i]);
		i++;
	}
}