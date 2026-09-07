/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 09:34:00 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:35:00 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	sim_init_dongles(t_simulation *sim, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (!dongle_init(&sim->dongles[i], 2))
		{
			while (i-- > 0)
				dongle_destroy(&sim->dongles[i]);
			return (0);
		}
		i++;
	}
	return (1);
}

void	sim_init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	sim->start_time = get_time_ms();
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_init(&sim->coders[i].state, NULL);
		sim->coders[i].id = i + 1;
		sim->coders[i].simulation = sim;
		sim->coders[i].compiles_count = 0;
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
}

int	sim_init(t_simulation *sim, t_config *config)
{
	int	n;

	n = config->number_of_coders;
	sim->config = *config;
	sim->stopped = 0;
	sim->coders = malloc(sizeof(t_coder) * n);
	sim->dongles = malloc(sizeof(t_dongle) * n);
	if (!sim->coders || !sim->dongles)
		return (free(sim->coders), free(sim->dongles), 0);
	if (!sim_init_dongles(sim, n))
		return (free(sim->coders), free(sim->dongles), 0);
	pthread_mutex_init(&sim->log, NULL);
	pthread_mutex_init(&sim->stop_lock, NULL);
	pthread_mutex_init(&sim->enqueue, NULL);
	sim_init_coders(sim);
	return (1);
}

void	sim_run(t_simulation *sim)
{
	pthread_t	monitor;
	int			i;
	int			n;

	n = 0;
	while (n < sim->config.number_of_coders)
	{
		if (pthread_create(&sim->coders[n].thread, NULL, coder_routine,
				&sim->coders[n]))
			break ;
		n++;
	}
	if (n == sim->config.number_of_coders && !pthread_create(&monitor, NULL,
			monitor_routine, sim))
		pthread_join(monitor, NULL);
	else
	{
		sim_stop(sim);
		monitor_wake_all(sim);
	}
	i = 0;
	while (i < n)
		pthread_join(sim->coders[i++].thread, NULL);
}

void	sim_destroy(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		dongle_destroy(&sim->dongles[i]);
		pthread_mutex_destroy(&sim->coders[i].state);
		i++;
	}
	pthread_mutex_destroy(&sim->log);
	pthread_mutex_destroy(&sim->stop_lock);
	pthread_mutex_destroy(&sim->enqueue);
	free(sim->coders);
	free(sim->dongles);
}
