/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sim_round.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/08/05 16:52:39 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:52:39 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	do_compile(t_simulation *sim, int id)
{
	struct timeval	tv;

	pthread_mutex_lock(&sim->coder_mutex);
	gettimeofday(&tv, NULL);
	sim->coder[id].last_compile = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
	sim->coder[id].state = COMPILING;
	pthread_mutex_unlock(&sim->coder_mutex);
	log_writing(sim, id, "is compiling");
	usleep(sim->ctx.time_compile * 1000);
	leave_dongles(sim, id);
}

static int	do_debug_refactor(t_simulation *sim, int id)
{
	pthread_mutex_lock(&sim->coder_mutex);
	sim->coder[id].nb_compilation += 1;
	sim->coder[id].state = DEBUGGING;
	pthread_mutex_unlock(&sim->coder_mutex);
	if (is_breaking(sim) == 1)
		return (0);
	log_writing(sim, id, "is debugging");
	usleep(sim->ctx.time_debug * 1000);
	if (is_breaking(sim) == 1)
		return (0);
	pthread_mutex_lock(&sim->coder_mutex);
	sim->coder[id].state = REFACTORING;
	pthread_mutex_unlock(&sim->coder_mutex);
	log_writing(sim, id, "is refactoring");
	usleep(sim->ctx.time_refactor * 1000);
	return (1);
}

void	*coder_routine(void *arg)
{
	t_info			*info;
	t_simulation	*sim;
	int				id;

	info = (t_info *) arg;
	sim = info->sim;
	id = info->id;
	while ((is_breaking(sim) == 0))
	{
		if (get_dongle(sim, id) == 0)
			break ;
		do_compile(sim, id);
		if (do_debug_refactor(sim, id) == 0)
			break ;
	}
	return (NULL);
}
