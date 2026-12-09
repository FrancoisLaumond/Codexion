/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   sim.c                                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/08/04 17:15:21 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:51:47 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_coder(t_simulation *sim, int i)
{
	struct timeval	tv;
	long long int	now;

	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
	if (now - sim->coder[i].last_compile > sim->ctx.time_burnout)
	{
		sim->coder[i].burn_out = 1;
		pthread_mutex_lock(&sim->stop_mutex);
		sim->breaking = 1;
		pthread_mutex_unlock(&sim->stop_mutex);
		log_writing(sim, i, "burned out");
		pthread_cond_broadcast(&sim->dongle_cond);
		return (1);
	}
	if (sim->coder[i].nb_compilation < sim->ctx.nb_compile)
		return (0);
	return (2);
}

static int	scan_coders(t_simulation *sim)
{
	int	i;
	int	result;
	int	check_compilation;

	i = 0;
	check_compilation = 0;
	while (i <= sim->ctx.nb_coders - 1)
	{
		result = check_coder(sim, i);
		if (result == 1)
			return (-1);
		if (result == 0)
			check_compilation += 1;
		i++;
	}
	return (check_compilation);
}

void	*monitor(void *arg)
{
	t_simulation	*sim;
	int				check_compilation;

	sim = (t_simulation *) arg;
	while (is_breaking(sim) == 0)
	{
		pthread_mutex_lock(&sim->coder_mutex);
		check_compilation = scan_coders(sim);
		pthread_mutex_unlock(&sim->coder_mutex);
		if (is_breaking(sim) == 1)
			break ;
		if (check_compilation == 0)
		{
			pthread_mutex_lock(&sim->stop_mutex);
			sim->breaking = 1;
			pthread_mutex_unlock(&sim->stop_mutex);
			pthread_cond_broadcast(&sim->dongle_cond);
			break ;
		}
		usleep(1000);
	}
	return (NULL);
}
