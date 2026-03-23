/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 14:23:59 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 19:08:45 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_core.h"

int	pick_fork(t_philo *philo, pthread_mutex_t *fork)
{
	pthread_mutex_lock(fork);
	if (!is_simulating(philo->sim))
	{
		pthread_mutex_unlock(fork);
		return (0);
	}
	return (1);
}

int	try_sleep(t_simulation *sim_data, long time)
{
	long	start;
	long	current;

	start = get_time();
	if (start == -1)
		return (0);
	while (1)
	{
		current = get_time();
		if (current == -1)
		{
			log_error(TIME_ERROR);
			return (0);
		}
		if (current - start >= time)
			break ;
		if (!is_simulating(sim_data))
			return (1);
		if (usleep(100) == -1)
		{
			log_error(TIME_ERROR);
			return (0);
		}
	}
	return (1);
}

int	log_philo_state(t_philo *philo, t_state s)
{
	long	current_time;

	pthread_mutex_lock(&philo->sim->print_lock);
	if (!is_simulating(philo->sim))
	{
		pthread_mutex_unlock(&philo->sim->print_lock);
		return (TRUST_ME);
	}
	current_time = get_time();
	if (current_time == -1)
	{
		pthread_mutex_unlock(&philo->sim->print_lock);
		return (TIME_ERROR);
	}
	log_state_free(philo, current_time, s);
	pthread_mutex_unlock(&philo->sim->print_lock);
	return (TRUST_ME);
}
