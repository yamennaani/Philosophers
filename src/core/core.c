/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   core.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 14:24:02 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/20 12:05:24 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_core.h"

void	*routine(void *arg)
{
	t_philo			*philo;
	t_simulation	*sim_data;

	philo = (t_philo *)arg;
	sim_data = philo->sim;
	if (!wait_sim_time(sim_data))
		return (stop_simulation(sim_data), NULL);
	if (philo->id % 2)
		philo_think(philo, THINK_MODE_STAGGERED);
	if (philo->sim->counts % 2
		&& philo->sim->eat_interval > philo->sim->sleep_interval
		&& philo->id == philo->sim->counts - 1)
	{
		philo_think(philo, THINK_MODE_LAST_PHILO);
		usleep(100);
	}
	while (is_simulating(sim_data))
	{
		if (!run_routine_cycle(philo))
			break ;
	}
	return (NULL);
}

int	monitor_check(t_data *data, t_philo *philo)
{
	long	current_time;

	pthread_mutex_lock(&data->simulation->meal_lock);
	if (data->simulation->philos_full == data->simulation->counts)
		return (stop_simulation(data->simulation),
			pthread_mutex_unlock(&data->simulation->meal_lock), 0);
	current_time = get_time();
	if (current_time == -1)
		return (stop_simulation(data->simulation),
			pthread_mutex_unlock(&data->simulation->meal_lock), 0);
	pthread_mutex_lock(&data->simulation->print_lock);
	pthread_mutex_lock(&data->simulation->death_lock);
	if (current_time - philo->last_meal_time >= data->simulation->die_interval)
	{
		data->simulation->is_simulating = 0;
		log_state_free(philo, current_time, p_die);
		pthread_mutex_unlock(&data->simulation->death_lock);
		pthread_mutex_unlock(&data->simulation->print_lock);
		pthread_mutex_unlock(&data->simulation->meal_lock);
		return (0);
	}
	pthread_mutex_unlock(&data->simulation->death_lock);
	pthread_mutex_unlock(&data->simulation->print_lock);
	pthread_mutex_unlock(&data->simulation->meal_lock);
	return (1);
}

void	*monitor(void *arg)
{
	t_data	*data;
	t_philo	*current;
	int		i;

	data = (t_data *)arg;
	i = 0;
	if (!wait_sim_time(data->simulation))
		return (stop_simulation(data->simulation), NULL);
	while (1)
	{
		i = 0;
		while (i < data->simulation->counts)
		{
			current = &data->philos[i];
			if (!monitor_check(data, current))
				return (NULL);
			i++;
			usleep(100);
		}
		usleep(100);
		if (!is_simulating(data->simulation))
			return (NULL);
	}
	return (NULL);
}

int	create_program_threads(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->simulation->counts)
	{
		if (pthread_create(&data->philos[i].thread, NULL, routine,
				&data->philos[i]) != TRUST_ME)
		{
			stop_simulation(data->simulation);
			while (i-- > 0)
				pthread_join(data->philos[i].thread, NULL);
			return (THREAD_ERROR);
		}
	}
	if (pthread_create(&data->monitor_thread, NULL, monitor, data) != TRUST_ME)
	{
		stop_simulation(data->simulation);
		i = data->simulation->counts;
		while (i-- > 0)
			pthread_join(data->philos[i].thread, NULL);
		return (THREAD_ERROR);
	}
	return (TRUST_ME);
}

int	join_threads(t_data *data)
{
	int	i;
	int	error;

	i = 0;
	while (i < data->simulation->counts)
	{
		error = pthread_join(data->philos[i].thread, NULL);
		if (error != TRUST_ME)
			return (THREAD_ERROR);
		i++;
	}
	error = pthread_join(data->monitor_thread, NULL);
	if (error != TRUST_ME)
		return (THREAD_ERROR);
	return (TRUST_ME);
}
