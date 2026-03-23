/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 14:28:50 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/20 12:05:54 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_core.h"

int	pick_forks(t_philo *philo)
{
	if (!pick_fork(philo, philo->left_fork))
		return (0);
	if (log_philo_state(philo, p_fork) != TRUST_ME)
	{
		pthread_mutex_unlock(philo->left_fork);
		return (0);
	}
	if (philo->left_fork == philo->right_fork)
		return (no_enough_forks(philo));
	if (!pick_fork(philo, philo->right_fork))
	{
		pthread_mutex_unlock(philo->left_fork);
		return (0);
	}
	if (log_philo_state(philo, p_fork) != TRUST_ME)
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		return (0);
	}
	return (1);
}

void	philo_eat(t_philo *philo)
{
	if (!pick_forks(philo))
		return ;
	if (log_philo_state(philo, p_eat) != TRUST_ME)
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		return ;
	}
	if (!set_last_meal_time(philo))
		return ;
	if (!try_sleep(philo->sim, philo->sim->eat_interval))
	{
		stop_simulation(philo->sim);
		return ;
	}
	if (!is_simulating(philo->sim))
	{
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
		return ;
	}
	on_meal_eaten(philo);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	philo_sleep(t_philo *philo)
{
	if (log_philo_state(philo, p_sleep) != TRUST_ME)
	{
		return ;
	}
	if (!try_sleep(philo->sim, philo->sim->sleep_interval))
		stop_simulation(philo->sim);
}

void	philo_think(t_philo *philo, t_think_state state)
{
	long	thinking_time;

	thinking_time = calculate_thinking_time(philo, state);
	if (state == THINK_MODE_DEFAULT)
	{
		if (log_philo_state(philo, p_think) != TRUST_ME)
			return ;
	}
	if (!try_sleep(philo->sim, thinking_time))
		stop_simulation(philo->sim);
}

void	run_state(t_philo *philo, t_state estate)
{
	if (!is_simulating(philo->sim))
		return ;
	if (estate == p_eat)
		philo_eat(philo);
	else if (estate == p_sleep)
		philo_sleep(philo);
	else if (estate == p_think)
		philo_think(philo, THINK_MODE_DEFAULT);
}
