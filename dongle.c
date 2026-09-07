/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:28 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	dongle_init(t_dongle *d, int capacity)
{
	if (!heap_init(&d->queue, capacity))
		return (0);
	pthread_mutex_init(&d->lock, NULL);
	pthread_cond_init(&d->cond, NULL);
	d->held = 0;
	d->available_at = 0;
	d->next_seq = 0;
	return (1);
}

void	dongle_destroy(t_dongle *d)
{
	heap_destroy(&d->queue);
	pthread_mutex_destroy(&d->lock);
	pthread_cond_destroy(&d->cond);
}

void	dongle_release(t_dongle *d, t_simulation *sim)
{
	pthread_mutex_lock(&d->lock);
	d->held = 0;
	d->available_at = get_time_ms() + sim->config.dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->lock);
}

int	dongle_enqueue(t_dongle *d, t_coder *coder)
{
	long	key;

	pthread_mutex_lock(&d->lock);
	key = dongle_key(d, coder);
	heap_push(&d->queue, key, d->next_seq, coder->id);
	d->next_seq++;
	pthread_mutex_unlock(&d->lock);
	return (1);
}

int	dongle_grant(t_dongle *d, t_coder *coder)
{
	pthread_mutex_lock(&d->lock);
	while (!dongle_ready(d, coder->id) && !sim_stopped(coder->simulation))
		dongle_wait(d, coder->id);
	if (sim_stopped(coder->simulation))
		return (pthread_mutex_unlock(&d->lock), 0);
	heap_pop(&d->queue);
	d->held = 1;
	return (pthread_mutex_unlock(&d->lock), 1);
}
