/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:14:06 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/18 10:48:00 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_dongle(t_dongle *d, int id, t_sim_data *data)
{
	d->id = id;
	d->taken = 0;
	d->count = 0;
	d->use_from = data->sim_start;
	d->data = data;
	if (pthread_cond_init(&d->cond, NULL) != 0)
		return (3);
	if (pthread_mutex_init(&d->lock, NULL) != 0)
	{
		pthread_cond_destroy(&d->cond);
		return (2);
	}
	return (0);
}
