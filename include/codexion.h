/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:34:15 by sgroenve          #+#    #+#             */
/*   Updated: 2026/12/22 15:19:09 by sgroenve         ###   ########.fr       */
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

# define MAX_ERRORS 10
# define INT_MAX 2147483647
# define MAX_CODERS 200

typedef struct s_sim_data	t_sim_data;
typedef struct s_dongle		t_dongle;
typedef struct s_coder		t_coder;

typedef enum e_schedule
{
	EDF,
	FIFO,
}	t_schedule;

typedef enum e_status
{
	GOT,
	STOP,
	BLOCKED,
}	t_status;

typedef enum e_coder_status
{
	DONE,
	BURNT,
	NOTHING,
}	t_coder_status;

typedef enum e_err_type
{
	FINE,
	COND,
	MUTEX,
	THREAD,
	MALLOC,
	MAX_INT,
	NON_INT,
	TOO_MANY,
	SCHEDULER,
	MISSING_ARG,
	NOT_POSITIVE,
}	t_err_type;

typedef enum e_location
{
	PARSE,
	SETUP,
	SIMULATION,
	THREAD_CREATE,
}	t_location;

typedef struct s_error
{
	int			nbr;
	t_location	loc;
	t_err_type	type;
}	t_error;

typedef struct s_error_list
{
	int			count;
	t_error		list[MAX_ERRORS];
}	t_errors;

typedef struct s_settings
{
	int			dc;
	int			noc;
	int			ttb;
	int			ttc;
	int			ttd;
	int			ttr;
	int			nocr;
	t_schedule	scheduler;
}	t_settings;

typedef struct s_order
{
	int		coder_id;
	long	key;
}	t_order;

struct s_dongle
{
	int				id;
	int				taken;
	int				count;
	long			use_from;
	t_order			orders[2];
	t_sim_data		*data;
};

struct s_coder
{
	int				id;
	int				compile_count;
	long			compile_start;
	long			not_before;
	t_dongle		*l_dongle;
	t_dongle		*h_dongle;
	pthread_t		thread;
	t_sim_data		*data;
	pthread_mutex_t	lock;
};

struct s_sim_data
{
	int				stop_sim;
	int				lock_ready;
	int				print_ready;
	int				coders_ready;
	int				dongles_ready;
	int				coders_started;
	int				monitor_started;
	int				ticket_nbr;
	pthread_mutex_t	table_lock;
	pthread_cond_t	table_cond;
	int				table_ready;
	long			sim_start;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor;
	t_settings		conf;
	pthread_mutex_t	lock;
	pthread_mutex_t	print_lock;
};

// Stuff

void		parse_args(int argc, char *args[], t_settings **settings,
				t_errors *errs);
void		setup(t_settings *settings, t_errors *errs, t_sim_data *data);
void		status_message(t_errors *errs, t_location loc);
void		free_resources(t_sim_data *sim);

// Error Utils

int			check_clear(t_errors *errs, t_location loc);
void		clear_errors(t_errors *errs);
void		add_error(t_errors *errs, t_location loc, t_err_type type, int nbr);

// Heap functions

int			heap_pop(t_dongle *d);
int			heap_peek(t_dongle *d);
int			heap_push(t_dongle *d, t_order new);
void		heap_remove(t_dongle *d, int id);

// Helpers

int			stop_check(t_sim_data *sim);
long		ms_now(void);
void		stop_set(t_sim_data *sim);
void		log_message( t_sim_data *sim, t_coder *coder,
				char *msg, int burnout);
void		sleep_slices(t_sim_data *sim, long duration);

// Dongle

int			init_dongle(t_dongle *d, int id, t_sim_data *data);
void		put_dongles(t_coder *c);

// Coder

int			init_coder(t_coder *c, int id, t_sim_data *data);
void		*coder_wrapper(void *arg);

// Coder Utils

int			coder_done(t_coder *c);
long		get_key(t_coder *c);
long		start_delay(t_coder *c);
void		wait_table(t_sim_data *sim, long time);
void		take_dongles(t_coder *c, long now);

// Monitor

int			wake_coders(t_sim_data *sim);
void		*monitor_wrapper(void *arg);

// Threads

int			start_threads(t_sim_data *sim, t_errors *errs);
void		join_threads(t_sim_data *sim);

// Arbiter

t_status	acquire_dongles(t_coder *c);
#endif