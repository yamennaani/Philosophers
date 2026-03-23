/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 19:02:55 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 18:52:44 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logger.h"
#include <stdio.h>

const char	*state_to_string(t_state s)
{
	if (s == none)
		return ("none");
	else if (s == p_think)
		return ("is thinking");
	else if (s == p_die)
		return ("died");
	else if (s == p_fork)
		return ("has taken a fork");
	else if (s == p_eat)
		return ("is eating");
	else if (s == p_sleep)
		return ("is sleeping");
	else
		return ("unknown");
}

const char	*state_to_color(t_state s)
{
	const char	*color;

	if (s == p_die)
		color = RED;
	else if (s == p_fork)
		color = YELLOW;
	else if (s == p_eat)
		color = GREEN;
	else if (s == p_sleep)
		color = CYAN;
	else if (s == p_think)
		color = PURPLE;
	else
		color = RESET;
	return (color);
}

void	log_error(int error_code)
{
	if (error_code == ARG_ERROR)
		ft_putstr_fd(RED "Arguments Error!\n" RESET, 2);
	else if (error_code == MALOC_ERROR)
		ft_putstr_fd(RED "Malloc Error!\n" RESET, 2);
	else if (error_code == INIT_ERROR)
		ft_putstr_fd(RED "Error while init Data\n" RESET, 2);
	else if (error_code == TIME_ERROR)
		ft_putstr_fd(RED "Error While getting Time\n" RESET, 2);
	else if (error_code == THREAD_ERROR)
		ft_putstr_fd(RED "Error in Threads\n" RESET, 2);
	else
		ft_putstr_fd(RED "Unknown Error code\n" RESET, 2);
}

void	log_state(t_philo *philo, long time, t_state current_state)
{
	const char		*color;
	const char		*str_state;
	t_simulation	*sim;

	sim = philo->sim;
	color = state_to_color(current_state);
	str_state = state_to_string(current_state);
	pthread_mutex_lock(&philo->sim->print_lock);
	printf("%s%ld %d %s%s\n", color, time - sim->start_time, philo->id + 1,
		str_state, RESET);
	pthread_mutex_unlock(&philo->sim->print_lock);
}

void	log_state_free(t_philo *philo, long time, t_state current_state)
{
	const char		*color;
	const char		*str_state;
	t_simulation	*sim;

	sim = philo->sim;
	color = state_to_color(current_state);
	str_state = state_to_string(current_state);
	printf("%s%ld %d %s%s\n", color, time - sim->start_time, philo->id + 1,
		str_state, RESET);
}
