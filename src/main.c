/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:42:15 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/17 17:38:40 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// int	main(int argc, char *argv[])
// {
// 	t_settings	*settings;
// 	t_errors	errs;
// 	t_sim_data	sim;

// 	clear_errors(&errs);
// 	parse_args(argc, argv, &settings, &errs);
// 	if (errs.count > 0)
// 	{
// 		status_message(&errs, PARSE);
// 		return (1);
// 	}
// 	clear_errors(&errs);
// 	setup(settings, &errs, &sim);
// 	free(settings);
// 	if (errs.count > 0)
// 		status_message(&errs, SETUP);
// 	else
// 		printf("to be made");
// 	free_resources();
// 	return (0);
// }


int	main(int argc, char *argv[])
{
	t_settings	*settings;
	t_errors	errs;
	t_sim_data	sim;

	clear_errors(&errs);
	parse_args(argc, argv, &settings, &errs);
	if (errs.count > 0)
	{
		status_message(&errs, PARSE);
		return (1);
	}
	clear_errors(&errs);
	setup(settings, &errs, &sim);
	free(settings);
	if (errs.count > 0)
		status_message(&errs, SETUP);
	else
		printf("to be made");
	free_resources();
	return (0);
}
