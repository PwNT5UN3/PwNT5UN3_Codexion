/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 02:41:00 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/12 21:34:02 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_coder_state(t_args *args, t_all_states *all_states, int index)
{
	t_coder_state	*current_state;

	current_state = &all_states->coder_states[index];
	current_state->args = args;
	current_state->coder_id = index + 1;
	current_state->finished = 0;
	current_state->last_compile = LONG_MAX;
	pthread_mutex_init(&current_state->coder_guard, NULL);
	current_state->dongle_1 = &all_states->dongle_states[index];
	if (index == args->num_of_coders - 1)
		current_state->dongle_2 = &all_states->dongle_states[0];
	else
		current_state->dongle_2 = &all_states->dongle_states[index + 1];
}

void	init_dongle_state(t_args *args, t_all_states *all_states, int index)
{
	t_dongle_state	*current_state;

	current_state = &all_states->dongle_states[index];
	current_state->args = args;
	current_state->last_release_time = 0;
	current_state->state = 0;
	pthread_mutex_init(&current_state->dongle_guard, NULL);
	current_state->coder_1 = &all_states->coder_states[index];
	if (index == 0)
		current_state->coder_2 = \
		&all_states->coder_states[args->num_of_coders - 1];
	else
		current_state->coder_2 = &all_states->coder_states[index - 1];
}

void	init_states(t_args *args, t_all_states *all_states)
{
	int	index;

	index = -1;
	while (++index < args->num_of_coders)
	{
		init_coder_state(args, all_states, index);
		init_dongle_state(args, all_states, index);
	}
}

int	get_all_states(t_args *args, t_all_states *all_states)
{
	all_states->coder_states = malloc(args->num_of_coders * \
		sizeof(t_coder_state));
	if (all_states->coder_states == NULL)
		return (0);
	all_states->dongle_states = malloc(args->num_of_coders * \
		sizeof(t_dongle_state));
	if (all_states->dongle_states == NULL)
		return (free(all_states->coder_states), 0);
	all_states->all_threads = malloc(args->num_of_coders * sizeof(pthread_t));
	if (all_states->all_threads == NULL)
		return (free(all_states->coder_states), \
			free(all_states->dongle_states), 0);
	init_states(args, all_states);
	return (1);
}

void	thread_manager(t_args *args)
{
	int				thread_counter;
	t_all_states	all_states;

	if (!get_all_states(args, &all_states))
		return ;
	pthread_mutex_lock(&args->arg_guard);
	args->all_states = &all_states;
	args->all_states_set = 1;
	pthread_mutex_unlock(&args->arg_guard);
	thread_counter = -1;
	args->start = get_unix_msecs() - 1;
	while (++thread_counter < args->num_of_coders)
	{
		pthread_create(&all_states.all_threads[thread_counter], NULL, coder, \
			&all_states.coder_states[thread_counter]);
	}
	while (--thread_counter > -1)
	{
		pthread_join(all_states.all_threads[thread_counter], NULL);
	}
	free(all_states.all_threads);
	free(all_states.dongle_states);
	free(all_states.coder_states);
	free(args->compile_times);
}
