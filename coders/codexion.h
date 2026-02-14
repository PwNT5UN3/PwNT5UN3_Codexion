/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 00:24:09 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/13 00:01:02 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include <limits.h>

struct							s_coder_state;
struct							s_dongle_state;

typedef struct s_coder_state	t_coder_state;
typedef struct s_dongle_state	t_dongle_state;

typedef struct s_all_states
{
	t_coder_state	*coder_states;
	t_dongle_state	*dongle_states;
	pthread_t		*all_threads;
}	t_all_states;

typedef struct s_args
{
	__uint8_t		validator;
	int				num_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refacor;
	int				num_of_compiles_required;
	int				dongle_cooldowm;
	int				affected_coder;
	char			*scheduler;
	int				ended;
	long			start;
	long			*compile_times;
	t_all_states	*all_states;
	__uint8_t		all_states_set;
	pthread_mutex_t	arg_guard;
	pthread_mutex_t	printer_guard;
	pthread_mutex_t	time_guard;
}	t_args;

typedef struct s_coder_state
{
	long			last_compile;
	int				coder_id;
	t_args			*args;
	__uint8_t		finished;
	t_dongle_state	*dongle_1;
	t_dongle_state	*dongle_2;
	pthread_mutex_t	coder_guard;
}	t_coder_state;

typedef struct s_dongle_state
{
	__uint8_t		state;
	long			last_release_time;
	int				id_queue[2];
	t_args			*args;
	t_coder_state	*coder_1;
	t_coder_state	*coder_2;
	pthread_mutex_t	dongle_guard;
}	t_dongle_state;

void	printer(t_args *args, int coder_id, int mode);
void	thread_manager(t_args *args);
long	get_unix_msecs(void);
void	*coder(void *void_arg);
int		grab_dongle(t_dongle_state *state, int dongle_num);
void	release_dongle(t_dongle_state *state, int has_compiled);
void	set_coder_as_finished(t_coder_state *coder_state);
int		may_i_has_dongle(t_dongle_state *state, int dongle_num);
void	*monitor(void *void_args);

#endif // CODEXION_H