/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amamun <amamun@student.42warsaw.pl>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 22:11:44 by amamun            #+#    #+#             */
/*   Updated: 2026/12/24 22:11:44 by amamun           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef CODEXION_H
# define CODEXION_H

# define HEAP_MAX 2

# include <stdio.h>
# include <unistd.h>
# include <limits.h>
# include <string.h>
# include <sys/time.h>
# include <pthread.h>
# include <stdlib.h>


typedef enum e_sched
{
	FIFO,
	EDF
}	t_sched;

typedef struct s_params
{
	int		no_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		no_of_compiles;
	int		dongle_cooldown;
	t_sched	scheduler;
}	t_params;


typedef struct s_request
{
	int coder_id;
	long key;
}	t_request;

typedef struct s_heap
{
	t_request array[HEAP_MAX];
	int size;
}	t_heap;



typedef struct s_sim	t_sim;


typedef struct s_dongle
{
	pthread_mutex_t mutex;
	pthread_cond_t cond;
	int is_taken;
	long available_at;
	t_heap queue;
} t_dongle;

typedef struct s_coder
{
	int id;
	pthread_t thread;
	t_dongle *left;
	t_dongle *right;
	long last_compile_start; 
	int compile_count;
	struct s_sim *sim;
}	t_coder;

struct s_sim
{
	t_params parameters;
	long start_time;
	int stop;
	t_coder *coders;
	t_dongle *dongles;
	pthread_mutex_t log_mutex;
	pthread_mutex_t state_mutex;
};

int	parse_uint(const char *s, int *out);
int	parse_args(int argc, char **argv, t_params *p);
long    get_time_ms(void);
void    precise_sleep(long duration_ms);
int init_dongles(t_sim *sim);
int init_sim(t_sim *sim);
void init_coders(t_sim *sim);
void destroy_sim(t_sim *sim);
void free_sim(t_sim *sim);
int comes_before(t_request a, t_request b);
void heap_push(t_heap *heap, t_request request);
void heap_pop(t_heap *heap);
int is_stopped(t_sim *sim);
void set_stop(t_sim *sim);
void log_state(t_coder *coder, const char *message);
#endif
