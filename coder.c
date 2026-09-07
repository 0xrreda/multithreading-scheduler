/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:18 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coder_routine(void *arg)
{
	t_coder			*coder;
	t_simulation	*sim;

	coder = (t_coder *)arg;
	sim = coder->simulation;
	if (coder->id % 2 == 0)
		usleep(500);
	while (!sim_stopped(sim))
	{
		if (!coder_compile(coder))
			break ;
		log_state(coder, "is debugging");
		precise_sleep(sim, sim->config.time_to_debug);
		log_state(coder, "is refactoring");
		precise_sleep(sim, sim->config.time_to_refactor);
	}
	return (NULL);
}

int	coder_compile(t_coder *coder)
{
	t_simulation	*sim;
	t_dongle		*first;
	t_dongle		*second;

	sim = coder->simulation;
	coder_pick(coder, &first, &second);
	dongle_enqueue_pair(first, second, coder);
	if (!dongle_grant(first, coder))
		return (0);
	if (first == second)
		return (coder_solo(coder));
	if (!dongle_grant(second, coder))
		return (dongle_release(first, sim), 0);
	coder_start_compile(coder);
	log_compile(coder);
	precise_sleep(sim, sim->config.time_to_compile);
	coder_end_compile(coder);
	dongle_release(first, sim);
	dongle_release(second, sim);
	return (1);
}
