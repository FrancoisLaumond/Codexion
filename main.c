/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/07/28 14:11:48 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:56:17 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	alloc_threads(t_ctx ctx, pthread_t **threads, t_info **infos)
{
	*threads = malloc(ctx.nb_coders * sizeof(pthread_t));
	*infos = malloc(ctx.nb_coders * sizeof(t_info));
	if (!*threads || !*infos)
		return (0);
	return (1);
}

static void	launch_coders(t_simulation *sim, pthread_t *threads,
	t_info	*infos, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		infos[i].sim = sim;
		infos[i].id = i;
		pthread_create(&threads[i], NULL, coder_routine, &infos[i]);
		i++;
	}
}

static void	join_all(pthread_t *threads, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_ctx			ctx;
	t_simulation	sim;
	pthread_t		*threads;
	t_info			*infos;
	pthread_t		monitor_thread;

	if (!parse(argc, argv, &ctx))
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	sim = init_sim(ctx);
	if (!alloc_threads(ctx, &threads, &infos))
	{
		fprintf(stderr, "Error: allocation failed\n");
		return (1);
	}
	launch_coders(&sim, threads, infos, ctx.nb_coders);
	pthread_create(&monitor_thread, NULL, monitor, &sim);
	join_all(threads, ctx.nb_coders);
	pthread_join(monitor_thread, NULL);
	free(threads);
	free(infos);
	return (0);
}
