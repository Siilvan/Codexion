/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status_message.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:10:40 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 10:56:26 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

char	*get_prefix(void)
{
	return ("\033[1;31m[ERROR]\033[0m");
}

char	*get_location(t_location loc)
{
	if (loc == PARSE)
		return ("parsing");
	else if (loc == SIMULATION)
		return ("simulation");
	else if (loc == SETUP)
		return ("setup");
	else if (loc == THREAD_CREATE)
		return ("thread crearion");
	else
		return ("");
}

void	err_msg_2(t_err_type type)
{
	char	*pre;

	pre = get_prefix();
	if (type == COND)
		fprintf(stderr, "%s - Initialising pthread cond failed.\n", pre);
	else if (type == MUTEX)
		fprintf(stderr, "%s - Initialising pthread mutex failed.\n", pre);
	else if (type == THREAD)
		fprintf(stderr, "%s - Initialising pthread thread failed.\n", pre);
}

void	err_msg(t_err_type type, int nbr)
{
	char	*pre;

	pre = get_prefix();
	if (type == MALLOC)
		fprintf(stderr, "%s - Malloc failed.\n", pre);
	else if (type == MAX_INT)
		fprintf(stderr, "%s - Argument %d is above max int.\n", pre, nbr);
	else if (type == NON_INT)
		fprintf(stderr, "%s - Argument %d must have a valid integer format.\n",
			pre, nbr);
	else if (type == MISSING_ARG)
		fprintf(stderr, "%s - Expected 8 arguments.\n", pre);
	else if (type == SCHEDULER)
		fprintf(stderr, "%s - Argument %d is neither 'fifo' nor 'edf'.\n",
			pre, nbr);
	else if (type == NOT_POSITIVE)
		fprintf(stderr, "%s - Argument %d must be greater than 0.\n", pre, nbr);
	else if (type == TOO_MANY)
		fprintf(stderr, "%s - Argument %d exceeds the maximum of %d coders.\n",
			pre, nbr, MAX_CODERS);
	else
		err_msg_2(type);
}

void	status_message(t_errors *errs, t_location loc)
{
	int	i;

	fprintf(stderr, "%s %d error(s) occurred during %s:\n", get_prefix(),
		errs->count, get_location(loc));
	i = 0;
	while (i < errs->count)
	{
		err_msg(errs->list[i].type, errs->list[i].nbr);
		i++;
	}
}
