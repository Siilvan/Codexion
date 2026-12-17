/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:01:14 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/17 15:33:39 by sgroenve         ###   ########.fr       */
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
