/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sim_utils_2.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/08/05 16:06:39 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:06:39 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_breaking(t_simulation *sim)
{
	int	value;

	pthread_mutex_lock(&sim->stop_mutex);
	value = sim->breaking;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (value);
}

// ----------------------------------------------------------------------------

static void	wait_turn(t_simulation *sim, int id)
{
	struct timespec	ts;

	while (is_breaking(sim) == 0
		&& (sim->heap->size == 0
			|| sim->heap->elems[0].coder != id
			|| ready_to_compile(sim, id) == 0))
	{
		clock_gettime(CLOCK_REALTIME, &ts);
		ts.tv_nsec += 10 * 1000000;
		if (ts.tv_nsec >= 1000000000)
		{
			ts.tv_sec += 1;
			ts.tv_nsec -= 1000000000;
		}
		pthread_cond_timedwait(&sim->dongle_cond, &sim->heap_mutex, &ts);
	}
}

static void	take_dongles(t_simulation *sim, int id)
{
	int	left;
	int	right;

	heap_pop(sim->heap);
	left = id;
	right = (id + 1) % sim->ctx.nb_coders;
	sim->dongle[left].taken = 1;
	sim->dongle[right].taken = 1;
	log_writing(sim, id, "has taken a dongle");
	log_writing(sim, id, "has taken a dongle");
}

int	get_dongle(t_simulation *sim, int id)
{
	t_heap_elem	elem;

	pthread_mutex_lock(&sim->heap_mutex);
	elem = create_ticket(sim, id);
	heap_push(sim->heap, elem);
	wait_turn(sim, id);
	if (is_breaking(sim) == 1)
	{
		pthread_mutex_unlock(&sim->heap_mutex);
		return (0);
	}
	take_dongles(sim, id);
	pthread_mutex_unlock(&sim->heap_mutex);
	return (1);
}

// ----------------------------------------------------------------------------

void	leave_dongles(t_simulation *sim, int id)
{
	int				left;
	int				right;
	struct timeval	tv;
	long long int	now;

	pthread_mutex_lock(&sim->heap_mutex);
	left = id;
	right = (id + 1) % sim->ctx.nb_coders;
	sim->dongle[left].taken = 0;
	sim->dongle[right].taken = 0;
	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
	sim->dongle[left].released_at = now;
	sim->dongle[right].released_at = now;
	pthread_cond_broadcast(&sim->dongle_cond);
	pthread_mutex_unlock(&sim->heap_mutex);
}
