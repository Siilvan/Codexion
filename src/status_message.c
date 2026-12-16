/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status_message.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:10:40 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/16 17:52:35 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

char	*get_prefix(char type)
{
	if (type == 'e')
		return ("\033[1;31m[ERROR]\033[0m");
	else if (type == 'k')
		return ("\033[1;32m[OKAY]\033[0m");
	else
		return ("");
}

char	*get_location(t_location loc)
{
	if (loc == PARSE)
		return ("parsing");
	else if (loc == SIMULATION)
		return ("simulation");
	else
		return ("");
}

void	err_msg(t_err_type type, int nbr)
{
	if (type == MALLOC)
		printf("%s - Malloc failed.\n", get_prefix('e'));
	else if (type == MAX_INT)
		printf("%s - Argument %d is above max int.\n",
			get_prefix('e'), nbr);
	else if (type == NON_INT)
		printf("%s - Argument %d must have a valid integer format.\n",
			get_prefix('e'), nbr);
	else if (type == MISSING_ARG)
		printf("%s - Expected 8 arguments.\n",
			get_prefix('e'));
	else if (type == SCHEDULER)
		printf("%s - Argument %d is neither of type 'fifo' nor 'edf'.\n",
			get_prefix('e'), nbr);
	else if (type == NOT_POSITIVE)
		printf("%s - Argument %d must be greater than 0.\n",
			get_prefix('e'), nbr);
	else if (type == TOO_MANY)
		printf("%s - Argument %d exceeds the maximum of %d coders.\n",
			get_prefix('e'), nbr, MAX_CODERS);
}

int	status_message(t_errors *errs, t_location loc)
{
	int	i;

	if (errs->count == 0)
	{
		printf("%s Everything passed successfully during the %s.\n",
			get_prefix('k'), get_location(loc));
		return (1);
	}
	printf("%s %d error(s) occurred during %s:\n", get_prefix('e'),
		errs->count, get_location(loc));
	i = 0;
	while (i < errs->count)
	{
		err_msg(errs->list[i].type, errs->list[i].nbr);
		i++;
	}
	return (0);
}
