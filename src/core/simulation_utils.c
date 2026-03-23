/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 18:29:48 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 19:02:26 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_core.h"

void	stop_simulation(t_simulation *sim_data)
{
	write_var(&sim_data->death_lock, &sim_data->is_simulating, 0);
}

int	is_simulating(t_simulation *sim_data)
{
	return (read_var(&sim_data->death_lock, &sim_data->is_simulating));
}

int	wait_sim_time(t_simulation *sim)
{
	long	current_time;

	while (1)
	{
		current_time = get_time();
		if (current_time == -1)
		{
			return (0);
		}
		if (current_time < sim->start_time)
			continue ;
		else
			break ;
	}
	return (1);
}
