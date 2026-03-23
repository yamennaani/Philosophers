/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 13:38:26 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 19:39:19 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_parser.h"

int	check_input(int argc, char **argv)
{
	int	i;

	if (argc > MAX_ARGUMENTS_COUNT || argc < MIN_ARGUMENTS_COUNT)
	{
		return (ARG_ERROR);
	}
	i = 1;
	while (i < argc)
	{
		if (!ft_isnum(argv[i]) || (ft_atoi(argv[i]) <= 0))
		{
			return (ARG_ERROR);
		}
		i++;
	}
	return (TRUST_ME);
}

int	init_simulation_data(t_simulation *sim, int argc, char **argv)
{
	if (pthread_mutex_init(&sim->print_lock, NULL) != 0)
		return (INIT_ERROR);
	if (pthread_mutex_init(&sim->death_lock, NULL) != 0)
		return (pthread_mutex_destroy(&sim->print_lock), INIT_ERROR);
	if (pthread_mutex_init(&sim->meal_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->print_lock);
		pthread_mutex_destroy(&sim->death_lock);
		return (INIT_ERROR);
	}
	sim->philos_full = 0;
	sim->is_simulating = 1;
	sim->counts = ft_atoi(argv[1]);
	sim->die_interval = ft_atoi(argv[2]);
	sim->eat_interval = ft_atoi(argv[3]);
	sim->sleep_interval = ft_atoi(argv[4]);
	if (argc == MAX_ARGUMENTS_COUNT)
		sim->eat_times = ft_atoi(argv[MAX_ARGUMENTS_COUNT - 1]);
	else
		sim->eat_times = -1;
	return (TRUST_ME);
}

void	init_philo(t_philo *philo, int id, t_data *data)
{
	philo->id = id;
	philo->last_meal_time = data->simulation->start_time;
	if (philo->id % 2 == 0)
	{
		philo->left_fork = &data->forks[id];
		philo->right_fork = &data->forks[(id + 1) % data->simulation->counts];
	}
	else
	{
		philo->left_fork = &data->forks[(id + 1) % data->simulation->counts];
		philo->right_fork = &data->forks[id];
	}
	philo->meals_counter = 0;
	philo->sim = data->simulation;
}

int	set_program_starttime(t_simulation *sim)
{
	long	start_time;

	start_time = get_time();
	if (start_time == -1)
	{
		return (0);
	}
	sim->start_time = start_time + (sim->counts * 10);
	return (1);
}

t_data	*init_program(t_simulation *sim)
{
	t_data	*data;
	int		i;

	data = new_data(sim);
	if (data == NULL)
		return (NULL);
	data->philos = ft_calloc(sim->counts, sizeof(t_philo));
	data->forks = ft_calloc(sim->counts, sizeof(pthread_mutex_t));
	if (data->philos == NULL || data->forks == NULL)
		return (remove_data(data, 0), NULL);
	i = -1;
	while (++i < sim->counts)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (remove_data(data, i), NULL);
	}
	if (!set_program_starttime(sim))
	{
		remove_data(data, data->simulation->counts);
		return (NULL);
	}
	i = -1;
	while (++i < sim->counts)
		init_philo(&data->philos[i], i, data);
	return (data);
}
