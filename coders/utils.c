/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 02:42:06 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/12 21:35:23 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_unix_msecs(void)
{
	struct timeval	now;
	long			unix_msecs;

	gettimeofday(&now, NULL);
	unix_msecs = now.tv_sec * 1000 + now.tv_usec / 1000;
	return (unix_msecs);
}

long	get_timestamp(t_args *args)
{
	return (get_unix_msecs() - args->start);
}

void	printer(t_args *args, int coder_id, int mode)
{
	pthread_mutex_lock(&args->printer_guard);
	if (mode != 4)
	{
		pthread_mutex_lock(&args->arg_guard);
		if (args->ended)
		{
			pthread_mutex_unlock(&args->arg_guard);
			pthread_mutex_unlock(&args->printer_guard);
			return ;
		}
		pthread_mutex_unlock(&args->arg_guard);
	}
	if (mode == 0)
		printf("%lu %d has taken a dongle\n", get_timestamp(args), coder_id);
	else if (mode == 1)
		printf("%lu %d is compiling\n", get_timestamp(args), coder_id);
	else if (mode == 2)
		printf("%lu %d is debugging\n", get_timestamp(args), coder_id);
	else if (mode == 3)
		printf("%lu %d is refactoring\n", get_timestamp(args), coder_id);
	else if (mode == 4)
		printf("%lu %d burned out\n", get_timestamp(args), coder_id);
	pthread_mutex_unlock(&args->printer_guard);
}

void	set_coder_as_finished(t_coder_state *coder_state)
{
	pthread_mutex_lock(&coder_state->args->time_guard);
	coder_state->args->compile_times[coder_state->coder_id - 1] = LONG_MAX;
	pthread_mutex_unlock(&coder_state->args->time_guard);
}
