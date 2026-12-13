/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:26:14 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 18:02:13 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* 1. Chequeo del burnout del coder */
static int	check_coder_burnout(t_coder *coder)
{
	long	elapsed;

	pthread_mutex_lock(&coder->mutex);
	elapsed = get_time_ms() - coder->last_compile_start;
	pthread_mutex_unlock(&coder->mutex);
	if (elapsed >= coder->data->time_to_burnout)
	{
		pthread_mutex_lock(&coder->data->print_mutex);
		if (!sim_has_ended(coder->data))
		{
			set_sim_ended(coder->data);
			printf("%ld %d burned out\n", get_time_ms()
				- coder->data->start_time, coder->id);
		}
		pthread_mutex_unlock(&coder->data->print_mutex);
		wake_all_dongles(coder->data);
		return (1);
	}
	return (0);
}

/* 2. Chequeo si terminaron las compilaciones */
static int	check_all_compiled(t_data *data)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_lock(&data->coder[i].mutex);
		count = data->coder[i].compile_count;
		pthread_mutex_unlock(&data->coder[i].mutex);
		if (count < data->number_of_compiles_required)
			return (0);
		i++;
	}
	set_sim_ended(data);
	wake_all_dongles(data);
	return (1);
}

/* 3. Rutina del monitor */
void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (!sim_has_ended(data))
	{
		i = 0;
		while (i < data->number_of_coders)
		{
			if (check_coder_burnout(&data->coder[i]))
				return (NULL);
			i++;
		}
		if (check_all_compiled(data))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
