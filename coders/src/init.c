/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:38:08 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/12 20:13:05 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_data_mutex(t_data *data)
{
	if (pthread_mutex_init(&data->state_mutex, NULL) != 0)
		return (0);
	data->init_mutex = 1;
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
		return (0);
	data->init_mutex = 2;
	return (1);
}

static int	init_one_dongle(t_data *data, int i)
{
	data->dongle[i].idx = i;
	data->dongle[i].data = data;
	data->dongle[i].heap = malloc(sizeof(t_heap_node)
			* data->number_of_coders);
	if (!data->dongle[i].heap)
		return (0);
	if (pthread_mutex_init(&data->dongle[i].mutex, NULL) != 0)
		return (free(data->dongle[i].heap), 0);
	if (pthread_cond_init(&data->dongle[i].cond, NULL) != 0)
	{
		pthread_mutex_destroy(&data->dongle[i].mutex);
		return (free(data->dongle[i].heap), 0);
	}
	return (1);
}

static int	init_dongles(t_data *data)
{
	int	i;

	i = 0;
	data->dongle = malloc(sizeof(t_dongle) * data->number_of_coders);
	if (!data->dongle)
		return (0);
	memset(data->dongle, 0, sizeof(t_dongle) * data->number_of_coders);
	while (i < data->number_of_coders)
	{
		if (!init_one_dongle(data, i))
			return (0);
		data->init_dongle++;
		i++;
	}
	return (1);
}

static int	init_coders(t_data *data)
{
	int	i;

	i = 0;
	data->coder = malloc(sizeof(t_coder) * data->number_of_coders);
	if (!data->coder)
		return (0);
	memset(data->coder, 0, sizeof(t_coder) * data->number_of_coders);
	while (i < data->number_of_coders)
	{
		data->coder[i].id = i + 1;
		data->coder[i].data = data;
		data->coder[i].left_dongle = &data->dongle[i];
		if (data->number_of_coders > 1)
			data->coder[i].right_dongle = &data->dongle[(i + 1)
				% data->number_of_coders];
		if (pthread_mutex_init(&data->coder[i].mutex, NULL) != 0)
			return (0);
		data->init_coder++;
		i++;
	}
	return (1);
}

int	init_simulation(t_data *data)
{
	if (!init_data_mutex(data)
		|| !init_dongles(data)
		|| !init_coders(data))
	{
		cleanup_simulation(data);
		return (0);
	}
	return (1);
}
