/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:04:00 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/12 14:34:43 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int ac, char **av)
{
	t_data	data;

	memset(&data, 0, sizeof(t_data));
	if (parse_args(ac, av, &data) == 0)
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (parse_args(ac, av, &data) == 1)
	{
		printf("DEVOLVER LOS 8 CAMPOS GUARDADOS");
	}
	printf("\n");
	return (0);
}
