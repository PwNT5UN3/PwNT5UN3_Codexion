/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 21:26:36 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/12 21:30:40 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	check_if_all_finished(t_args *args)
{
	int	index;

	index = -1;
	if (!args->all_states_set)
		return (0);
	while (++index < args->num_of_coders)
	{
		if (!args->all_states->coder_states[index].finished)
			return (0);
		if (index == args->num_of_coders - 1)
			return (1);
	}
	return (0);
}

void	*monitor(void *void_args)
{
	t_args			*args;
	int				should_end;
	int				burnt_coder;

	should_end = 0;
	burnt_coder = -1;
	args = (t_args *)void_args;
	while (1)
	{
		pthread_mutex_lock(&args->arg_guard);
		if (args->affected_coder != -1 || check_if_all_finished(args))
			should_end = 1;
		if (should_end == 1 && args->affected_coder != -2)
			burnt_coder = args->affected_coder;
		if (should_end == 1)
			args->ended = 1;
		pthread_mutex_unlock(&args->arg_guard);
		if (should_end == 1)
			break ;
		usleep(100);
	}
	if (burnt_coder != -1)
		printer(args, burnt_coder, 4);
	return (NULL);
}
