/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:47 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *h, int capacity)
{
	h->nodes = NULL;
	h->size = 0;
	h->capacity = 0;
	if (capacity < 1)
		return (0);
	h->nodes = malloc(sizeof(t_node) * capacity);
	if (!h->nodes)
		return (0);
	h->capacity = capacity;
	return (1);
}

void	heap_push(t_heap *h, long priority, long tiebreaker, int coder_id)
{
	if (h->size >= h->capacity)
		return ;
	h->nodes[h->size].priority = priority;
	h->nodes[h->size].tiebreaker = tiebreaker;
	h->nodes[h->size].coder_id = coder_id;
	h->size++;
	if (h->size == 2 && heap_less(&(h->nodes[1]), &(h->nodes[0])))
		heap_swap(&(h->nodes[0]), &(h->nodes[1]));
}

int	heap_pop(t_heap *h)
{
	int	id;

	if (h->size == 0)
		return (-1);
	id = h->nodes[0].coder_id;
	h->size--;
	if (h->size > 0)
		h->nodes[0] = h->nodes[1];
	return (id);
}

void	heap_destroy(t_heap *h)
{
	free(h->nodes);
	h->nodes = NULL;
	h->size = 0;
	h->capacity = 0;
}
