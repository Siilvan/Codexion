/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:42:15 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/16 17:57:02 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char *argv[])
{
	t_settings	*settings;
	t_errors	errs;

	clear_errors(&errs);
	parse_args(argc, argv, &settings, &errs);
	if (!status_message(&errs, PARSE))
	{
		free_resources();
		return (1);
	}
	free_resources();
	return (0);
}
