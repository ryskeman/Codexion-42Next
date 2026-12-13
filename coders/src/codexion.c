/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:04:00 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 18:05:33 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wake_all_dongles(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_mutex_lock(&data->dongle[i].mutex);
		pthread_cond_broadcast(&data->dongle[i].cond);
		pthread_mutex_unlock(&data->dongle[i].mutex);
		i++;
	}
}

static int	start_coders(t_data *data)
{
	int	i;

	i = 0;
	data->start_time = get_time_ms();
	while (i < data->number_of_coders)
	{
		data->coder[i].last_compile_start = data->start_time;
		if (pthread_create(&data->coder[i].thread, NULL,
				coder_routine, &data->coder[i]) != 0)
		{
			set_sim_ended(data);
			wake_all_dongles(data);
			while (--i >= 0)
				pthread_join(data->coder[i].thread, NULL);
			return (0);
		}
		i++;
	}
	return (1);
}

static void	join_coders(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_coders)
	{
		pthread_join(data->coder[i].thread, NULL);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_data	data;

	memset(&data, 0, sizeof(t_data));
	if (!parse_args(ac, av, &data))
		return (fprintf(stderr, "Error: invalid arguments\n"), 1);
	if (!init_simulation(&data))
		return (1);
	if (start_coders(&data))
	{
		if (pthread_create(&data.monitor_thread,
				NULL, monitor_routine, &data) != 0)
		{
			set_sim_ended(&data);
			wake_all_dongles(&data);
		}
		else
			pthread_join(data.monitor_thread, NULL);
		join_coders(&data);
	}
	cleanup_simulation(&data);
	return (0);
}
