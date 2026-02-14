/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 02:39:25 by mawelsch          #+#    #+#             */
/*   Updated: 2026/02/13 01:56:54 by mawelsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	release_dongle(t_dongle_state *state, int has_compiled)
{
	pthread_mutex_lock(&state->dongle_guard);
	if (has_compiled == 1)
	{
		state->last_release_time = get_unix_msecs();
		state->state = 2;
	}
	else
	{
		state->state = 0;
	}
	pthread_mutex_unlock(&state->dongle_guard);
}

int	grab_dongle(t_dongle_state *state, int dongle_num)
{
	int	success;

	success = 0;
	pthread_mutex_lock(&state->dongle_guard);
	if (state->state != 0)
		return (pthread_mutex_unlock(&state->dongle_guard), 0);
	pthread_mutex_unlock(&state->dongle_guard);
	if (may_i_has_dongle(state, dongle_num) == 1)
	{
		success = 1;
		pthread_mutex_lock(&state->dongle_guard);
		state->state = 1;
		pthread_mutex_unlock(&state->dongle_guard);
	}
	return (success);
}
