/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shared.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:12:23 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/20 12:08:03 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHARED_H
# define SHARED_H

# include <pthread.h>

typedef enum e_state
{
	none,
	p_die,
	p_think,
	p_fork,
	p_eat,
	p_sleep
}					t_state;

typedef enum e_think_state
{
	THINK_MODE_DEFAULT = 0,
	THINK_MODE_STAGGERED,
	THINK_MODE_LAST_PHILO
}					t_think_state;

typedef struct s_simulation
{
	int				counts;
	int				die_interval;
	int				eat_interval;
	int				sleep_interval;
	int				eat_times;
	long			start_time;
	int				is_simulating;
	int				philos_full;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	death_lock;
}					t_simulation;

typedef struct s_philo
{
	int				id;
	int				meals_counter;
	long			last_meal_time;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_simulation	*sim;
	pthread_t		thread;
}					t_philo;

typedef struct s_data
{
	t_simulation	*simulation;
	t_philo			*philos;
	pthread_mutex_t	*forks;
	pthread_t		monitor_thread;
}					t_data;

# define MIN_ARGUMENTS_COUNT 5
# define MAX_ARGUMENTS_COUNT 6

// Errors Table
# define TRUST_ME 0
# define ARG_ERROR 1
# define MALOC_ERROR 2
# define INIT_ERROR 3
# define TIME_ERROR 4
# define THREAD_ERROR 5

# define RED "\033[0;31m"
# define GREEN "\033[0;32m"
# define YELLOW "\033[0;33m"
# define BLUE "\033[0;34m"
# define MAGENTA "\033[0;35m"
# define CYAN "\033[0;36m"
# define PURPLE "\033[0;35m"
# define RESET "\033[0m"

#endif
