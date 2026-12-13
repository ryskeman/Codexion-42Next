/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:33:17 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 14:25:59 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* 1. Calcula la prioridad con el que el coder entra en la cola del dongle */
static long	get_priority(t_coder *coder, t_dongle *dongle)
{
	long	deadline;

	if (coder->data->scheduler == FIFO)
		return (dongle->ticket_counter++);
	pthread_mutex_lock(&coder->mutex);
	deadline = coder->last_compile_start + coder->data->time_to_burnout;
	pthread_mutex_unlock(&coder->mutex);
	return (deadline);
}

/* 2. Mantiene al hilo dormido mientras la simulación siga activa*/
static void	wait_for_turn(t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;

	while (!sim_has_ended(coder->data))
	{
		if (!dongle->in_use
			&& get_time_ms() >= dongle->available_at
			&& dongle->heap[0].coder_id == coder->id)
			break ;
		if (!dongle->in_use && dongle->heap[0].coder_id == coder->id)
		{
			ts.tv_sec = dongle->available_at / 1000L;
			ts.tv_nsec = (dongle->available_at % 1000L) * 1000000L;
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
	}
}

/* 3. Funcion para coger un dongle siguiendo logica */
int	take_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	if (sim_has_ended(coder->data))
		return (pthread_mutex_unlock(&dongle->mutex), 0);
	heap_push(dongle, coder->id, get_priority(coder, dongle));
	wait_for_turn(coder, dongle);
	heap_remove_coder(dongle, coder->id);
	if (sim_has_ended(coder->data))
		return (pthread_mutex_unlock(&dongle->mutex), 0);
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->mutex);
	print_status(coder, "has taken a dongle");
	return (1);
}

/* 4. Función para devolver el dongle siguiendo la logica */
void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->in_use = 0;
	dongle->available_at = get_time_ms() + coder->data->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
