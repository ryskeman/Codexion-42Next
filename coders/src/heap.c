/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 23:33:22 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 01:12:53 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap_nodes(t_heap_node *a, t_heap_node *b)
{
	t_heap_node	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	heapify_up(t_dongle *dongle, int idx)
{
	int	parent;

	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (dongle->heap[idx].priority < dongle->heap[parent].priority)
		{
			swap_nodes(&dongle->heap[idx], &dongle->heap[parent]);
			idx = parent;
		}
		else
			break ;
	}
}

static void	heapify_down(t_dongle *dongle, int idx)
{
	int	smallest;
	int	left;
	int	right;

	while (1)
	{
		smallest = idx;
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		if (left < dongle->heap_size
			&& dongle->heap[left].priority < dongle->heap[smallest].priority)
			smallest = left;
		if (right < dongle->heap_size
			&& dongle->heap[right].priority < dongle->heap[smallest].priority)
			smallest = right;
		if (smallest == idx)
			break ;
		swap_nodes(&dongle->heap[idx], &dongle->heap[smallest]);
		idx = smallest;
	}
}

void	heap_push(t_dongle *dongle, int coder_id, long priority)
{
	int	idx;

	idx = dongle->heap_size;
	dongle->heap[idx].coder_id = coder_id;
	dongle->heap[idx].priority = priority;
	dongle->heap_size++;
	heapify_up(dongle, idx);
}

void	heap_remove_coder(t_dongle *dongle, int coder_id)
{
	int	i;

	i = 0;
	while (i < dongle->heap_size && dongle->heap[i].coder_id != coder_id)
		i++;
	if (i == dongle->heap_size)
		return ;
	dongle->heap_size--;
	if (i < dongle->heap_size)
	{
		dongle->heap[i] = dongle->heap[dongle->heap_size];
		heapify_up(dongle, i);
		heapify_down(dongle, i);
	}
}
