/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 09:34:00 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:56 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	monitor_wake_all(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].lock);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].lock);
		i++;
	}
}

int	monitor_burnout(t_simulation *sim)
{
	int		i;
	long	last;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state);
		last = sim->coders[i].last_compile_start;
		pthread_mutex_unlock(&sim->coders[i].state);
		if (get_time_ms() - last > sim->config.time_to_burnout)
			return (sim->coders[i].id);
		i++;
	}
	return (0);
}

int	monitor_done(t_simulation *sim)
{
	int		i;
	long	count;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state);
		count = sim->coders[i].compiles_count;
		pthread_mutex_unlock(&sim->coders[i].state);
		if (count < sim->config.number_of_compiles_required)
			return (0);
		i++;
	}
	return (1);
}

void	monitor_report(t_simulation *sim, int id)
{
	pthread_mutex_lock(&sim->log);
	sim_stop(sim);
	printf("%ld %d burned out\n", get_time_ms() - sim->start_time, id);
	pthread_mutex_unlock(&sim->log);
}

void	*monitor_routine(void *arg)
{
	t_simulation	*sim;
	int				id;

	sim = (t_simulation *)arg;
	while (1)
	{
		id = monitor_burnout(sim);
		if (id)
		{
			monitor_report(sim, id);
			break ;
		}
		if (monitor_done(sim))
		{
			sim_stop(sim);
			break ;
		}
		usleep(250);
	}
	monitor_wake_all(sim);
	return (NULL);
}
