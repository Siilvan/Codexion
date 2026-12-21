/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_list_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:04:56 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 12:20:00 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	clear_errors(t_errors *errs)
{
	errs->count = 0;
}

void	add_error(t_errors *errs, t_location loc, t_err_type type, int nbr)
{
	if (errs->count >= MAX_ERRORS)
		return ;
	errs->list[errs->count].type = type;
	errs->list[errs->count].nbr = nbr;
	errs->list[errs->count].loc = loc;
	errs->count++;
}

int	check_clear(t_errors *errs, t_location loc)
{
	if (errs->count > 0)
	{
		status_message(errs, loc);
		clear_errors(errs);
		return (1);
	}
	clear_errors(errs);
	return (0);
}
