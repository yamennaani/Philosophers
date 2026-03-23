/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 19:03:43 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/20 12:04:00 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_core.h"

int	set_last_meal_time(t_philo *philo)
{
	pthread_mutex_lock(&philo->sim->meal_lock);
	philo->last_meal_time = get_time();
	if (philo->last_meal_time == -1)
	{
		stop_simulation(philo->sim);
		pthread_mutex_unlock(&philo->sim->meal_lock);
		return (0);
	}
	pthread_mutex_unlock(&philo->sim->meal_lock);
	return (1);
}

int	no_enough_forks(t_philo *philo)
{
	if (try_sleep(philo->sim, philo->sim->die_interval * 2))
	{
		stop_simulation(philo->sim);
		pthread_mutex_unlock(philo->left_fork);
		return (0);
	}
	pthread_mutex_unlock(philo->left_fork);
	return (0);
}

void	on_meal_eaten(t_philo *philo)
{
	pthread_mutex_lock(&philo->sim->meal_lock);
	philo->meals_counter++;
	if (philo->sim->eat_times != -1
		&& philo->meals_counter >= philo->sim->eat_times)
		philo->sim->philos_full++;
	pthread_mutex_unlock(&philo->sim->meal_lock);
}

int	run_routine_cycle(t_philo *philo)
{
	run_state(philo, p_eat);
	if (philo->sim->eat_times != -1
		&& philo->meals_counter >= philo->sim->eat_times)
	{
		return (0);
	}
	run_state(philo, p_sleep);
	run_state(philo, p_think);
	return (1);
}

long	calculate_thinking_time(t_philo *philo, t_think_state think_state)
{
	if (think_state == THINK_MODE_STAGGERED)
		return (philo->sim->eat_interval / 2);
	if (think_state == THINK_MODE_LAST_PHILO)
		return (philo->sim->eat_interval + 100);
	if (philo->sim->counts % 2
		&& philo->sim->eat_interval >= philo->sim->sleep_interval)
	{
		return (philo->sim->eat_interval);
	}
	return (0);
}
