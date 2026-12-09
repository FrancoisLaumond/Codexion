/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   stack.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/08/04 17:09:59 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:31:10 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	heap_init(t_heap *heap, const char *scheduler)
{
	heap->size = 0;
	heap->scheduler = scheduler;
}

// ----------------------------------------------------------------------------

void	heap_push(t_heap *heap, t_heap_elem elem)
{
	int			current;
	int			parent;
	t_heap_elem	tmp;

	heap->elems[heap->size] = elem;
	heap->size += 1;
	current = heap->size - 1;
	while (current > 0)
	{
		parent = (current - 1) / 2;
		if (!is_more_priority(heap, heap->elems[current], heap->elems[parent]))
			break ;
		tmp = heap->elems[parent];
		heap->elems[parent] = heap->elems[current];
		heap->elems[current] = tmp;
		current = parent;
	}
}

// ----------------------------------------------------------------------------

static int	best_child(t_heap *heap, int curr)
{
	int	left;
	int	right;
	int	best;

	left = 2 * curr + 1;
	right = 2 * curr + 2;
	best = curr;
	if (left < heap->size
		&& is_more_priority(heap, heap->elems[left], heap->elems[best]))
		best = left;
	if (right < heap->size
		&& is_more_priority(heap, heap->elems[right], heap->elems[best]))
		best = right;
	return (best);
}

t_heap_elem	heap_pop(t_heap *heap)
{
	t_heap_elem	tmp;
	t_heap_elem	out;
	int			curr;
	int			best;

	out = heap->elems[0];
	heap->elems[0] = heap->elems[heap->size - 1];
	heap->size -= 1;
	curr = 0;
	while (1)
	{
		best = best_child(heap, curr);
		if (best == curr)
			break ;
		tmp = heap->elems[curr];
		heap->elems[curr] = heap->elems[best];
		heap->elems[best] = tmp;
		curr = best;
	}
	return (out);
}

// ----------------------------------------------------------------------------

int	is_more_priority(t_heap *heap, t_heap_elem a, t_heap_elem b)
{
	if (strcmp(heap->scheduler, "fifo") == 0)
		return (a.ticket < b.ticket);
	else
		return (a.deadline < b.deadline);
}
