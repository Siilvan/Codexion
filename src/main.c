/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:42:15 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/21 12:25:35 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char *argv[])
{
	t_settings	*settings;
	t_errors	errs;
	t_sim_data	sim;

	clear_errors(&errs);
	parse_args(argc, argv, &settings, &errs);
	if (check_clear(&errs, PARSE) != 0)
	{
		free(settings);
		return (1);
	}
	setup(settings, &errs, &sim);
	free(settings);
	if (check_clear(&errs, SETUP) == 0)
		start_threads(&sim, &errs);
	join_threads(&sim);
	free_resources(&sim);
	return (check_clear(&errs, THREAD_CREATE));
}
