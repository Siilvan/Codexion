/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_list_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:04:56 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/16 17:30:47 by sgroenve         ###   ########.fr       */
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
