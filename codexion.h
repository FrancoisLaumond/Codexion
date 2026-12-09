/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   codexion.h                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/07/28 14:13:13 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/05 16:07:00 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# define _DEFAULT_SOURCE
# define MAX_CODERS 1000
# include <string.h>
# include <stdio.h>
# include <time.h>
# include <limits.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>
# include <unistd.h>

typedef enum e_state
{
	COMPILING,
	DEBUGGING,
	REFACTORING,
	WAITING
}	t_state;

typedef struct s_ctx
{
	int			nb_coders;
	int			nb_dongle;
	int			time_burnout;
	int			time_compile;
	int			time_debug;
	int			time_refactor;
	int			nb_compile;
	int			dgl_cooldown;
	const char	*scheduler;
}	t_ctx;

typedef struct s_heap_elem
{
	int				coder;
	long			ticket;
	long long int	deadline;
}	t_heap_elem;

typedef struct s_heap
{
	t_heap_elem	elems[MAX_CODERS];
	int			size;
	const char	*scheduler;
}	t_heap;

typedef struct s_dongle
{
	int				taken;
	long long int	released_at;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	int				nb_compilation;
	long long int	last_compile;
	int				burn_out;
	t_state			state;
}	t_coder;

typedef struct s_simulation
{
	t_ctx			ctx;
	t_coder			*coder;
	t_dongle		*dongle;
	t_heap			*heap;
	long long int	t0;
	int				breaking;
	int				nb_coder_deploy;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	heap_mutex;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	coder_mutex;
	pthread_cond_t	dongle_cond;
	int				nb_ticket;
}	t_simulation;

typedef struct s_info
{
	t_simulation	*sim;
	int				id;
}	t_info;

int				ft_str_to_int(const char *str, int *result);
int				parse(int argc, char **argv, t_ctx *ctx);
int				is_more_priority(t_heap *heap, t_heap_elem a, t_heap_elem b);
void			heap_push(t_heap *heap, t_heap_elem elem);
void			heap_init(t_heap *heap, const char *scheduler);
t_heap_elem		heap_pop(t_heap *heap);
t_simulation	init_sim(t_ctx ctx);
int				ready_to_compile(t_simulation *sim, int id);
t_heap_elem		create_ticket(t_simulation *sim, int id);
void			leave_dongles(t_simulation *sim, int id);
void			log_writing(t_simulation *sim, int id, char *message);
int				get_dongle(t_simulation *sim, int id);
void			*coder_routine(void *arg);
void			*monitor(void *arg);
int				is_breaking(t_simulation *sim);

#endif
