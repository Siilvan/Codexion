/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:34:15 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/16 17:51:16 by sgroenve         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>

# define COMPILE 1
# define DEBUG 2
# define REFACTOR 3
# define MAX_ERRORS 10
# define INT_MAX 2147483647
# define MAX_CODERS 200

typedef enum e_schedule
{
	FIFO,
	EDF
}	t_schedule;

typedef enum e_err_type
{
	FINE,
	MALLOC,
	MAX_INT,
	NOT_POSITIVE,
	NON_INT,
	MISSING_ARG,
	SCHEDULER,
	TOO_MANY
}	t_err_type;

typedef enum e_location
{
	PARSE,
	SIMULATION,
}	t_location;

typedef struct s_error
{
	t_err_type	type;
	t_location	loc;
	int			nbr;
}	t_error;

typedef struct s_error_list
{
	t_error		list[MAX_ERRORS];
	int			count;
}	t_errors;

typedef struct s_settings
{
	int			noc;
	int			ttb;
	int			ttc;
	int			ttd;
	int			ttr;
	int			nocr;
	int			dc;
	t_schedule	scheduler;
}	t_settings;

typedef struct s_coder
{
	int	id;
	int	compile_count;
	int	status;
}	t_coder;

void	parse_args(int argc, char *args[], t_settings **settings,
			t_errors *errs);
void	free_resources(void);
int		status_message(t_errors *errs, t_location loc);
void	clear_errors(t_errors *errs);
void	add_error(t_errors *errs, t_location loc, t_err_type type, int nbr);

#endif