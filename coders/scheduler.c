/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 02:37:16 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/13 01:58:46 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	update_queue(t_dongle_state *state)
{
	pthread_mutex_lock(&state->args->time_guard);
	if (state->args->compile_times[state->coder_1->coder_id - 1] < \
		state->args->compile_times[state->coder_2->coder_id - 1] || \
		(state->args->compile_times[state->coder_1->coder_id - 1] == \
		state->args->compile_times[state->coder_2->coder_id - 1] && \
		state->coder_1->coder_id % 2 == 1))
	{
		state->id_queue[0] = state->coder_1->coder_id;
		state->id_queue[1] = state->coder_2->coder_id;
	}
	else
	{
		state->id_queue[0] = state->coder_2->coder_id;
		state->id_queue[1] = state->coder_1->coder_id;
	}
	pthread_mutex_unlock(&state->args->time_guard);
}

int	check_dongle_one(t_dongle_state *state)
{
	update_queue(state);
	if (!strcmp(state->args->scheduler, "fifo"))
	{
		return (1);
	}
	else if (!strcmp(state->args->scheduler, "edf") && \
		state->coder_1->coder_id == state->id_queue[0])
	{
		return (1);
	}
	return (0);
}

int	check_dongle_two(t_dongle_state *state)
{
	update_queue(state);
	if (!strcmp(state->args->scheduler, "fifo"))
	{
		return (1);
	}
	else if (!strcmp(state->args->scheduler, "edf") && \
		state->coder_2->coder_id == state->id_queue[0])
	{
		return (1);
	}
	return (0);
}

int	may_i_has_dongle(t_dongle_state *state, int dongle_num)
{
	pthread_mutex_lock(&state->dongle_guard);
	if ((state->args->dongle_cooldowm + state->last_release_time) \
		<= get_unix_msecs() && state->state == 2)
		state->state = 0;
	if (state->state != 0)
		return (pthread_mutex_unlock(&state->dongle_guard), 0);
	if (dongle_num == 1)
	{
		pthread_mutex_unlock(&state->dongle_guard);
		return (check_dongle_one(state));
	}
	else if (dongle_num == 2)
	{
		pthread_mutex_unlock(&state->dongle_guard);
		return (check_dongle_two(state));
	}
	return (pthread_mutex_unlock(&state->dongle_guard), 0);
	pthread_mutex_unlock(&state->dongle_guard);
}
