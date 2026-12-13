/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fernfern <fernfern@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:03:33 by fernfern          #+#    #+#             */
/*   Updated: 2026/12/13 18:07:39 by fernfern         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_data		t_data;
typedef struct s_coder		t_coder;
typedef struct s_dongle		t_dongle;
typedef struct s_heap_node	t_heap_node;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_heap_node
{
	int		coder_id;
	long	priority;
}			t_heap_node;

typedef struct s_dongle
{
	int				idx;
	int				in_use;
	long			available_at;
	long			ticket_counter;
	int				heap_size;
	t_data			*data;
	t_heap_node		*heap;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
}					t_dongle;

typedef struct s_coder
{
	int				id;
	long			last_compile_start;
	int				compile_count;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	t_data			*data;
	pthread_t		thread;
	pthread_mutex_t	mutex;
}					t_coder;

typedef struct s_data
{
	int				number_of_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				number_of_compiles_required;
	long			dongle_cooldown;
	long			start_time;
	int				sim_ended;
	int				init_mutex;
	int				init_dongle;
	int				init_coder;
	t_scheduler		scheduler;
	t_coder			*coder;
	t_dongle		*dongle;
	pthread_t		monitor_thread;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	print_mutex;
}					t_data;

int		parse_args(int ac, char **av, t_data *data);
int		init_simulation(t_data *data);
void	cleanup_simulation(t_data *data);

/* utils.c */
long	get_time_ms(void);
int		sim_has_ended(t_data *data);
void	set_sim_ended(t_data *data);
void	precise_sleep(long duration_ms, t_data *data);
void	print_status(t_coder *coder, const char *status);

/* codexion.c */
void	wake_all_dongles(t_data *data);

/* heap.c */
void	heap_push(t_dongle *dongle, int coder_id, long priority);
void	heap_remove_coder(t_dongle *dongle, int coder_id);

/* dongles.c */
int		take_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongle(t_coder *coder, t_dongle *dongle);

/* routine.c */
void	*coder_routine(void *arg);

/* monitor.c */
void	*monitor_routine(void *arg);

#endif