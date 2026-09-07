/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rkadri <rkadri@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 03:41:38 by rkadri            #+#    #+#             */
/*   Updated: 2026/09/04 08:34:24 by rkadri           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_config		t_config;
typedef struct s_dongle		t_dongle;
typedef struct s_coder		t_coder;
typedef struct s_simulation	t_simulation;
typedef struct s_node		t_node;
typedef struct s_heap		t_heap;

struct						s_node
{
	long					priority;
	long					tiebreaker;
	int						coder_id;
};

struct						s_heap
{
	t_node					*nodes;
	int						size;
	int						capacity;
};

struct						s_config
{
	int						number_of_coders;
	int						time_to_burnout;
	int						time_to_compile;
	int						time_to_debug;
	int						time_to_refactor;
	int						number_of_compiles_required;
	int						dongle_cooldown;
	char					*scheduler;
	int						use_edf;
};

struct						s_dongle
{
	pthread_mutex_t			lock;
	pthread_cond_t			cond;
	t_heap					queue;
	int						held;
	long					available_at;
	long					next_seq;
};

struct						s_coder
{
	pthread_mutex_t			state;
	pthread_t				thread;
	int						id;
	long					compiles_count;
	long					last_compile_start;
	t_simulation			*simulation;
};

struct						s_simulation
{
	pthread_mutex_t			log;
	pthread_mutex_t			stop_lock;
	pthread_mutex_t			enqueue;
	t_config				config;
	t_coder					*coders;
	t_dongle				*dongles;
	long					start_time;
	int						stopped;
};

char						*parse_config(char **argv, t_config *config);

long						get_time_ms(void);
void						precise_sleep(t_simulation *sim, long ms);
void						to_timespec(struct timespec *ts, long target_ms);

int							heap_init(t_heap *h, int capacity);
void						heap_push(t_heap *h, long priority, long tiebreaker,
								int coder_id);
int							heap_pop(t_heap *h);
void						heap_destroy(t_heap *h);

void						heap_swap(t_node *a, t_node *b);
int							heap_less(t_node *a, t_node *b);
int							heap_peek(t_heap *h);

int							sim_stopped(t_simulation *sim);
void						sim_stop(t_simulation *sim);
void						log_state(t_coder *coder, char *msg);
void						log_compile(t_coder *coder);

void						*coder_routine(void *arg);
int							coder_compile(t_coder *coder);

void						coder_pick(t_coder *coder, t_dongle **first,
								t_dongle **second);
int							coder_solo(t_coder *coder);
void						coder_start_compile(t_coder *coder);
void						coder_end_compile(t_coder *coder);

int							dongle_init(t_dongle *d, int capacity);
void						dongle_destroy(t_dongle *d);
void						dongle_release(t_dongle *d, t_simulation *sim);
int							dongle_enqueue(t_dongle *d, t_coder *coder);
void						dongle_enqueue_pair(t_dongle *a, t_dongle *b,
								t_coder *coder);
int							dongle_grant(t_dongle *d, t_coder *coder);

int							dongle_ready(t_dongle *d, int id);
void						dongle_wait(t_dongle *d, int id);
long						dongle_key(t_dongle *d, t_coder *coder);

int							sim_init(t_simulation *sim, t_config *config);
int							sim_init_dongles(t_simulation *sim, int n);
void						sim_init_coders(t_simulation *sim);
void						sim_run(t_simulation *sim);
void						sim_destroy(t_simulation *sim);

void						*monitor_routine(void *arg);
int							monitor_burnout(t_simulation *sim);
int							monitor_done(t_simulation *sim);
void						monitor_report(t_simulation *sim, int id);
void						monitor_wake_all(t_simulation *sim);

#endif
