/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_data.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:30:14 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/22 15:19:17 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	check_init(int res, t_errors *errs)
{
	if (res == 0)
		return (0);
	else if (res == 1)
		add_error(errs, SETUP, MALLOC, -1);
	else if (res == 2)
		add_error(errs, SETUP, MUTEX, -1);
	else if (res == 3)
		add_error(errs, SETUP, COND, -1);
	else if (res == 4)
		add_error(errs, SETUP, THREAD, -1);
	return (1);
}

static int	init_table(t_sim_data *d)
{
	if (pthread_mutex_init(&d->table_lock, NULL) != 0)
		return (2);
	if (pthread_cond_init(&d->table_cond, NULL) != 0)
	{
		pthread_mutex_destroy(&d->table_lock);
		return (3);
	}
	d->table_ready = 1;
	return (0);
}

int	init_sim_data(t_settings *settings, t_sim_data *d)
{
	int	res;

	memset(d, 0, sizeof(t_sim_data));
	d->conf = *settings;
	d->coders = malloc(sizeof(t_coder) * settings->noc);
	d->dongles = malloc(sizeof(t_dongle) * settings->noc);
	if (!d->coders || !d->dongles)
		return (1);
	if (pthread_mutex_init(&d->lock, NULL) != 0)
		return (2);
	d->lock_ready = 1;
	if (pthread_mutex_init(&d->print_lock, NULL) != 0)
		return (2);
	d->print_ready = 1;
	res = init_table(d);
	if (res != 0)
		return (res);
	d->sim_start = ms_now();
	return (0);
}

void	wire_dongles(t_sim_data *data)
{
	int	i;

	i = 0;
	while (i < data->conf.noc)
	{
		if (i == data->conf.noc - 1)
		{
			data->coders[i].l_dongle = &data->dongles[0];
			data->coders[i].h_dongle = &data->dongles[i];
		}
		else
		{
			data->coders[i].l_dongle = &data->dongles[i];
			data->coders[i].h_dongle = &data->dongles[i + 1];
		}
		i++;
	}
}

void	setup(t_settings *settings, t_errors *errs, t_sim_data *data)
{
	int	i;

	if (check_init(init_sim_data(settings, data), errs))
		return ;
	i = 0;
	while (i < settings->noc)
	{
		if (check_init(init_coder(&data->coders[i], i, data), errs))
			return ;
		data->coders_ready++;
		if (check_init(init_dongle(&data->dongles[i], i, data), errs))
			return ;
		data->dongles_ready++;
		i++;
	}
	wire_dongles(data);
}
