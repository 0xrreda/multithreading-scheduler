/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:20 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	coder_pick(t_coder *coder, t_dongle **first, t_dongle **second)
{
	t_simulation	*sim;

	sim = coder->simulation;
	*first = &sim->dongles[coder->id - 1];
	*second = &sim->dongles[coder->id % sim->config.number_of_coders];
}

int	coder_solo(t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->simulation;
	log_state(coder, "has taken a dongle");
	while (!sim_stopped(sim))
		precise_sleep(sim, 1);
	return (0);
}

void	coder_start_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->state);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->state);
}

void	coder_end_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->state);
	coder->compiles_count++;
	pthread_mutex_unlock(&coder->state);
}
