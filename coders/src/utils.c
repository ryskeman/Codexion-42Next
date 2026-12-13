/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 23:29:42 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 00:09:08 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

int	sim_has_ended(t_data *data)
{
	int	ended;

	pthread_mutex_lock(&data->state_mutex);
	ended = data->sim_ended;
	pthread_mutex_unlock(&data->state_mutex);
	return (ended);
}

void	set_sim_ended(t_data *data)
{
	pthread_mutex_lock(&data->state_mutex);
	data->sim_ended = 1;
	pthread_mutex_unlock(&data->state_mutex);
}

void	precise_sleep(long duration_ms, t_data *data)
{
	long	start;

	start = get_time_ms();
	while (!sim_has_ended(data))
	{
		if ((get_time_ms() - start) >= duration_ms)
			break ;
		usleep(500);
	}
}

void	print_status(t_coder *coder, const char *status)
{
	long	ts;

	pthread_mutex_lock(&coder->data->print_mutex);
	if (!sim_has_ended(coder->data))
	{
		ts = get_time_ms() - coder->data->start_time;
		printf("%ld %d %s\n", ts, coder->id, status);
	}
	pthread_mutex_unlock(&coder->data->print_mutex);
}
