/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:04:09 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/16 17:57:30 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_settings(t_settings **settings, char *args[])
{
	*settings = malloc(sizeof(t_settings));
	if (!*settings)
		return (0);
	(*settings)->noc = atoi(args[0]);
	(*settings)->ttb = atoi(args[1]);
	(*settings)->ttc = atoi(args[2]);
	(*settings)->ttd = atoi(args[3]);
	(*settings)->ttr = atoi(args[4]);
	(*settings)->nocr = atoi(args[5]);
	(*settings)->dc = atoi(args[6]);
	if (!strcmp("fifo", args[7]))
		(*settings)->scheduler = FIFO;
	else
		(*settings)->scheduler = EDF;
	return (1);
}

t_err_type	check_number(char *str, int allow_zero)
{
	long long	n;

	if (*str == '\0')
		return (NON_INT);
	n = 0;
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (NON_INT);
		if (n <= INT_MAX)
			n = n * 10 + (*str - '0');
		str++;
	}
	if (n > INT_MAX)
		return (MAX_INT);
	if (n == 0 && !allow_zero)
		return (NOT_POSITIVE);
	return (FINE);
}

void	check_numbers(char *args[], t_errors *errs)
{
	int			i;
	t_err_type	res;

	i = 1;
	while (i < 8)
	{
		res = check_number(args[i], i >= 4);
		if (res != FINE)
			add_error(errs, PARSE, res, i);
		else if (i == 1 && atoi(args[i]) > MAX_CODERS)
			add_error(errs, PARSE, TOO_MANY, i);
		i++;
	}
}

void	parse_args(int argc, char *args[], t_settings **settings,
	t_errors *errs)
{
	*settings = NULL;
	if (argc != 9)
	{
		add_error(errs, PARSE, MISSING_ARG, -1);
		return ;
	}
	check_numbers(args, errs);
	if (strcmp("fifo", args[8]) && strcmp("edf", args[8]))
		add_error(errs, PARSE, SCHEDULER, 8);
	if (errs->count > 0)
		return ;
	if (!init_settings(settings, args + 1))
		add_error(errs, PARSE, MALLOC, -1);
}
