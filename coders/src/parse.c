/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:43:13 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/12 14:38:53 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_space(char c)
{
	return (c == 32 || (c >= 9 && c <= 13));
}

static int	parse_long(const char *str, long *out)
{
	int		i;
	long	res;

	i = 0;
	res = 0;
	while (is_space(str[i]))
		i++;
	if (str[i] == '-')
		return (0);
	if (str[i] == '+')
		i++;
	if (str[i] < '0' || str[i] > '9')
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i++] - '0');
		if (res > INT_MAX)
			return (0);
	}
	while (is_space(str[i]))
		i++;
	*out = res;
	return (str[i] == '\0');
}

static int	parse_int(const char *str, int *out)
{
	long	tmp;

	if (!parse_long(str, &tmp))
		return (0);
	*out = (int)tmp;
	return (1);
}

static int	parse_scheduler(const char *str, t_scheduler *sched)
{
	if (strcmp(str, "fifo") == 0)
	{
		*sched = FIFO;
		return (1);
	}
	if (strcmp(str, "edf") == 0)
	{
		*sched = EDF;
		return (1);
	}
	return (0);
}

int	parse_args(int ac, char **av, t_data *data)
{
	if (ac != 9)
		return (0);
	if (!parse_int(av[1], &data->number_of_coders)
		|| !parse_long(av[2], &data->time_to_burnout)
		|| !parse_long(av[3], &data->time_to_compile)
		|| !parse_long(av[4], &data->time_to_debug)
		|| !parse_long(av[5], &data->time_to_refactor)
		|| !parse_int(av[6], &data->number_of_compiles_required)
		|| !parse_long(av[7], &data->dongle_cooldown)
		|| !parse_scheduler(av[8], &data->scheduler))
		return (0);
	if (data->number_of_coders <= 0 || data->time_to_burnout <= 0
		|| data->number_of_compiles_required <= 0)
		return (0);
	return (1);
}
