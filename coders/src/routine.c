/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 11:33:00 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 16:51:21 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* 1. Hacer que pares pidan 1o rigth y los impares left */
static int	acquire_dongles(t_coder *coder)
{
	if (coder->data->number_of_coders == 1)
	{
		if (take_dongle(coder, coder->left_dongle))
		{
			while (!sim_has_ended(coder->data))
				usleep(500);
			release_dongle(coder, coder->left_dongle);
		}
		return (0);
	}
	if (coder->id % 2 == 0)
	{
		if (!take_dongle(coder, coder->right_dongle))
			return (0);
		if (!take_dongle(coder, coder->left_dongle))
			return (release_dongle(coder, coder->right_dongle), 0);
	}
	else
	{
		if (!take_dongle(coder, coder->left_dongle))
			return (0);
		if (!take_dongle(coder, coder->right_dongle))
			return (release_dongle(coder, coder->left_dongle), 0);
	}
	return (1);
}

/* 2. Acción de compilar con su logica interna, recibe coder */
static void	compile_action(t_coder *coder)
{
	pthread_mutex_lock(&coder->mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->mutex);
	print_status(coder, "is compiling");
	precise_sleep(coder->data->time_to_compile, coder->data);
	pthread_mutex_lock(&coder->mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->mutex);
	release_dongle(coder, coder->left_dongle);
	release_dongle(coder, coder->right_dongle);
}

/* 3. Debug and refactor y logica interna, recibe coder */
static void	debug_and_refactor(t_coder *coder)
{
	if (sim_has_ended(coder->data))
		return ;
	print_status(coder, "is debugging");
	precise_sleep(coder->data->time_to_debug, coder->data);
	if (sim_has_ended(coder->data))
		return ;
	print_status(coder, "is refactoring");
	precise_sleep(coder->data->time_to_refactor, coder->data);
}

/* 4. Rutina del coder recibe arg*/
void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->id % 2 == 0)
		usleep(1000);
	while (!sim_has_ended(coder->data))
	{
		if (!acquire_dongles(coder))
			break ;
		compile_action(coder);
		debug_and_refactor(coder);
	}
	return (NULL);
}
