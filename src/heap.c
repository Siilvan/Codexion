/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 17:02:03 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/17 17:34:59 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_compare(t_order new, t_order old)
{
	if (new.key > old.key)
		return (0);
	else if (new.key < old.key)
		return (1);
	else if (new.coder_id < old.coder_id)
		return (1);
	else
		return (0);
}

void	heap_swap(t_dongle *d)
{
	t_order	temp;

	temp = d->orders[0];
	d->orders[0] = d->orders[1];
	d->orders[1] = temp;
}

int	heap_push(t_dongle *d, t_order new)
{
	if (d->count >= 2)
		return (1);
	d->orders[d->count] = new;
	if (d->count == 1)
	{
		if (heap_compare(new, d->orders[0]))
			heap_swap(d);
	}
	d->count++;
	return (0);
}

int	heap_peek(t_dongle *d)
{
	if (d->count <= 0)
		return (-1);
	return (d->orders[0].coder_id);
}

int	heap_pop(t_dongle *d)
{
	if (d->count <= 0)
		return (1);
	if (d->count == 2)
		d->orders[0] = d->orders[1];
	d->count--;
	return (0);
}
