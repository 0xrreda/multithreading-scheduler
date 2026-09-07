/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/03 03:27:02 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	dongle_ready(t_dongle *d, int id)
{
	if (d->held || heap_peek(&d->queue) != id)
		return (0);
	if (get_time_ms() < d->available_at)
		return (0);
	return (1);
}

void	dongle_wait(t_dongle *d, int id)
{
	struct timespec	ts;

	if (heap_peek(&d->queue) == id && !d->held)
	{
		to_timespec(&ts, d->available_at);
		pthread_cond_timedwait(&d->cond, &d->lock, &ts);
	}
	else
		pthread_cond_wait(&d->cond, &d->lock);
}

long	dongle_key(t_dongle *d, t_coder *coder)
{
	if (coder->simulation->config.use_edf)
		return (coder->last_compile_start
			+ coder->simulation->config.time_to_burnout);
	return (d->next_seq);
}

void	dongle_enqueue_pair(t_dongle *a, t_dongle *b, t_coder *coder)
{
	t_simulation	*sim;

	sim = coder->simulation;
	pthread_mutex_lock(&sim->enqueue);
	dongle_enqueue(a, coder);
	if (a != b)
		dongle_enqueue(b, coder);
	pthread_mutex_unlock(&sim->enqueue);
}
