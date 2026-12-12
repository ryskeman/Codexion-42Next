/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:04:00 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/12 20:22:37 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int ac, char **av)
{
	t_data	data;

	memset(&data, 0, sizeof(t_data));
	if (!parse_args(ac, av, &data))
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (!init_simulation(&data))
		return (1);
	cleanup_simulation(&data);
	return (0);
}
