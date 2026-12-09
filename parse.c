/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: flaumond <flaumond@learner.42.tech>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/07/28 14:12:29 by flaumond         #+#    #+#              */
/*   Updated: 2026/08/04 11:18:58 by flaumond        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_str_to_int(const char *str, int *result)
{
	long	value;
	int		i;

	i = 0;
	value = 0;
	if (!str[0])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > INT_MAX)
			return (0);
		i++;
	}
	*result = (int) value;
	return (1);
}

int	parse(int argc, char **argv, t_ctx *ctx)
{
	if (argc != 9)
		return (0);
	if (!ft_str_to_int(argv[1], &ctx->nb_coders) || ctx->nb_coders <= 0)
		return (0);
	ctx->nb_dongle = ctx->nb_coders;
	if (!ft_str_to_int(argv[6], &ctx->nb_compile) || ctx->nb_compile <= 0)
		return (0);
	if (!ft_str_to_int(argv[2], &ctx->time_burnout) || ctx->time_burnout <= 0)
		return (0);
	if (!ft_str_to_int(argv[3], &ctx->time_compile) || ctx->time_compile <= 0)
		return (0);
	if (!ft_str_to_int(argv[4], &ctx->time_debug) || ctx->time_debug <= 0)
		return (0);
	if (!ft_str_to_int(argv[5], &ctx->time_refactor) || ctx->time_refactor <= 0)
		return (0);
	if (!ft_str_to_int(argv[7], &ctx->dgl_cooldown) || ctx->dgl_cooldown < 0)
		return (0);
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
		return (0);
	ctx->scheduler = argv[8];
	return (1);
}
