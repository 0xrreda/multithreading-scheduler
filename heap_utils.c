/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:31:48 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:51 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	heap_swap(t_node *a, t_node *b)
{
	t_node	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

int	heap_less(t_node *a, t_node *b)
{
	if (a->priority != b->priority)
		return (a->priority < b->priority);
	if (a->tiebreaker != b->tiebreaker)
		return (a->tiebreaker < b->tiebreaker);
	return (a->coder_id < b->coder_id);
}

int	heap_peek(t_heap *h)
{
	if (h->size == 0)
		return (-1);
	return (h->nodes[0].coder_id);
}
