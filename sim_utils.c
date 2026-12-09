/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sim_utils.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/08/03 17:42:23 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:43:44 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_coders(t_simulation *sim, t_ctx ctx)
{
	int	i;

	i = 0;
	while (i < ctx.nb_coders)
	{
		sim->coder[i].id = i;
		sim->coder[i].burn_out = 0;
		sim->coder[i].last_compile = sim->t0;
		sim->coder[i].nb_compilation = 0;
		sim->coder[i].state = WAITING;
		i++;
	}
}

static void	init_dongles(t_simulation *sim, t_ctx ctx)
{
	int	i;

	i = 0;
	while (i < ctx.nb_dongle)
	{
		sim->dongle[i].taken = 0;
		sim->dongle[i].released_at = sim->t0;
		i++;
	}
}

t_simulation	init_sim(t_ctx ctx)
{
	t_simulation	sim;
	struct timeval	tv;

	sim.coder = malloc(ctx.nb_coders * sizeof(t_coder));
	sim.dongle = malloc(ctx.nb_dongle * sizeof(t_dongle));
	sim.heap = malloc(sizeof(t_heap));
	if (!sim.coder || !sim.dongle || !sim.heap)
		return (sim);
	sim.ctx = ctx;
	gettimeofday(&tv, NULL);
	sim.t0 = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
	init_coders(&sim, ctx);
	init_dongles(&sim, ctx);
	heap_init(sim.heap, ctx.scheduler);
	sim.breaking = 0;
	sim.nb_ticket = 0;
	pthread_mutex_init(&sim.log_mutex, NULL);
	pthread_mutex_init(&sim.heap_mutex, NULL);
	pthread_mutex_init(&sim.stop_mutex, NULL);
	pthread_mutex_init(&sim.coder_mutex, NULL);
	pthread_cond_init(&sim.dongle_cond, NULL);
	return (sim);
}

// ----------------------------------------------------------------------------

int	ready_to_compile(t_simulation *sim, int id)
{
	int				left;
	int				right;
	long long int	now;
	struct timeval	tv;

	left = id;
	right = (id + 1) % sim->ctx.nb_coders;
	if (left == right)
		return (0);
	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
	if (sim->dongle[left].taken == 0
		&& sim->dongle[right].taken == 0
		&& now - sim->dongle[left].released_at >= sim->ctx.dgl_cooldown
		&& now - sim->dongle[right].released_at >= sim->ctx.dgl_cooldown)
	{
		return (1);
	}
	return (0);
}

t_heap_elem	create_ticket(t_simulation *sim, int id)
{
	t_heap_elem	elem;

	sim->nb_ticket += 1;
	elem.coder = id;
	elem.ticket = sim->nb_ticket;
	elem.deadline = sim->coder[id].last_compile + sim->ctx.time_burnout;
	return (elem);
}
