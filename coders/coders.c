/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coders.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 02:43:00 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/12 23:49:00 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	burnt_out(t_coder_state *state)
{
	pthread_mutex_lock(&state->args->arg_guard);
	if (state->args->compile_times[state->coder_id - 1] + \
		state->args->time_to_burnout <= get_unix_msecs())
	{
		if (state->args->affected_coder != -1)
		{
			pthread_mutex_unlock(&state->args->arg_guard);
			return (1);
		}
		state->args->affected_coder = state->coder_id;
		pthread_mutex_unlock(&state->args->arg_guard);
		return (1);
	}
	pthread_mutex_unlock(&state->args->arg_guard);
	return (0);
}

int	sleep_for_n(long time, t_coder_state *state)
{
	long	start;
	int		counter;

	counter = 0;
	start = get_unix_msecs();
	while (get_unix_msecs() - start < time)
	{
		pthread_mutex_lock(&state->args->arg_guard);
		if (state->args->ended)
		{
			pthread_mutex_unlock(&state->args->arg_guard);
			break ;
		}
		pthread_mutex_unlock(&state->args->arg_guard);
		if (counter == 50)
			if (burnt_out(state))
				return (0);
		counter %= 50;
		counter++;
		usleep(100);
	}
	if (burnt_out(state))
		return (0);
	return (1);
}

int	compile_n_sleep(t_coder_state *coder_state, int *comp_counter)
{
	printer(coder_state->args, coder_state->coder_id, 0);
	*comp_counter += 1;
	printer(coder_state->args, coder_state->coder_id, 1);
	coder_state->args->compile_times[coder_state->coder_id - 1] = \
		get_unix_msecs();
	if (!sleep_for_n(coder_state->args->time_to_compile, coder_state))
		return (0);
	release_dongle(coder_state->dongle_1, 1);
	release_dongle(coder_state->dongle_2, 1);
	printer(coder_state->args, coder_state->coder_id, 2);
	if (!sleep_for_n(coder_state->args->time_to_debug, coder_state))
		return (0);
	printer(coder_state->args, coder_state->coder_id, 3);
	if (!sleep_for_n(coder_state->args->time_to_refacor, coder_state))
		return (0);
	if (*comp_counter == coder_state->args->num_of_compiles_required)
		coder_state->finished = 1;
	return (1);
}

int	try_compile(t_coder_state *coder_state, int *comp_counter)
{
	if (!may_i_has_dongle(coder_state->dongle_1, 1) || \
		!may_i_has_dongle(coder_state->dongle_2, 2))
		return (1);
	if (grab_dongle(coder_state->dongle_2, 2))
	{
		printer(coder_state->args, coder_state->coder_id, 0);
		if (grab_dongle(coder_state->dongle_1, 1))
		{
			if (!compile_n_sleep(coder_state, comp_counter))
				return (0);
		}
	}
	return (1);
}

void	*coder(void *void_arg)
{
	t_coder_state	*coder_state;
	int				comp_counter;
	int				should_end;

	comp_counter = 0;
	should_end = 0;
	coder_state = (t_coder_state *)void_arg;
	pthread_mutex_lock(&coder_state->args->time_guard);
	coder_state->args->compile_times[coder_state->coder_id - 1] = \
		coder_state->args->start;
	pthread_mutex_unlock(&coder_state->args->time_guard);
	while (1)
	{
		pthread_mutex_lock(&coder_state->args->arg_guard);
		if (coder_state->args->ended)
			should_end = 1;
		pthread_mutex_unlock(&coder_state->args->arg_guard);
		if (burnt_out(coder_state) || should_end)
			return (set_coder_as_finished(coder_state), NULL);
		if (coder_state->dongle_1 == coder_state->dongle_2)
			continue ;
		if (!try_compile(coder_state, &comp_counter))
			return (set_coder_as_finished(coder_state), NULL);
	}
}
