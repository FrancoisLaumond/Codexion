/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   log.c                                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/08/04 15:34:59 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/04 17:10:11 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_writing(t_simulation *sim, int id, char *message)
{
	struct timeval	tv;
	long long int	now;

	gettimeofday(&tv, NULL);
	now = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
	now -= sim->t0;
	pthread_mutex_lock(&sim->log_mutex);
	printf("%lld %d %s\n", now, id, message);
	pthread_mutex_unlock(&sim->log_mutex);
}
