/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:42:11 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 01:13:25 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	cleanup_coders(t_data *data)
{
	int	i;

	i = 0;
	if (!data->coder)
		return ;
	while (i < data->init_coder)
	{
		pthread_mutex_destroy(&data->coder[i].mutex);
		i++;
	}
	free(data->coder);
	data->coder = NULL;
}

static void	cleanup_dongles(t_data *data)
{
	int	i;

	i = 0;
	if (!data->dongle)
		return ;
	while (i < data->init_dongle)
	{
		pthread_mutex_destroy(&data->dongle[i].mutex);
		pthread_cond_destroy(&data->dongle[i].cond);
		free(data->dongle[i].heap);
		i++;
	}
	free(data->dongle);
	data->dongle = NULL;
}

static void	cleanup_mutex(t_data *data)
{
	if (data->init_mutex >= 1)
		pthread_mutex_destroy(&data->state_mutex);
	if (data->init_mutex >= 2)
		pthread_mutex_destroy(&data->print_mutex);
}

void	cleanup_simulation(t_data *data)
{
	cleanup_coders(data);
	cleanup_dongles(data);
	cleanup_mutex(data);
}
