/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:35:08 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	sim_stopped(t_simulation *sim)
{
	int	value;

	pthread_mutex_lock(&sim->stop_lock);
	value = sim->stopped;
	pthread_mutex_unlock(&sim->stop_lock);
	return (value);
}

void	sim_stop(t_simulation *sim)
{
	pthread_mutex_lock(&sim->stop_lock);
	sim->stopped = 1;
	pthread_mutex_unlock(&sim->stop_lock);
}

void	log_state(t_coder *coder, char *msg)
{
	t_simulation	*sim;
	long			time_now;

	sim = coder->simulation;
	pthread_mutex_lock(&sim->log);
	if (!sim_stopped(sim))
	{
		time_now = get_time_ms() - sim->start_time;
		printf("%ld %d %s\n", time_now, coder->id, msg);
	}
	pthread_mutex_unlock(&sim->log);
}

void	log_compile(t_coder *coder)
{
	t_simulation	*sim;
	long			t;

	sim = coder->simulation;
	pthread_mutex_lock(&sim->log);
	if (!sim_stopped(sim))
	{
		t = get_time_ms() - sim->start_time;
		printf("%ld %d has taken a dongle\n", t, coder->id);
		printf("%ld %d has taken a dongle\n", t, coder->id);
		printf("%ld %d is compiling\n", t, coder->id);
	}
	pthread_mutex_unlock(&sim->log);
}
