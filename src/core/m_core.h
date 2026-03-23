/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_core.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 14:24:08 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/20 12:04:17 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef M_CORE_H
# define M_CORE_H

# include "../../shared/shared.h"
# include "../parser/logger.h"
# include "../utils/utils.h"

void	stop_simulation(t_simulation *sim_data);
int		is_simulating(t_simulation *sim_data);
int		pick_fork(t_philo *philo, pthread_mutex_t *fork);
int		try_sleep(t_simulation *sim_data, long time);
void	run_state(t_philo *philo, t_state estate);
int		log_philo_state(t_philo *philo, t_state s);
void	philo_think(t_philo *philo, t_think_state think_state);
int		wait_sim_time(t_simulation *sim);
int		set_last_meal_time(t_philo *philo);
int		no_enough_forks(t_philo *philo);
void	on_meal_eaten(t_philo *philo);
int		run_routine_cycle(t_philo *philo);
long	calculate_thinking_time(t_philo *philo, t_think_state think_state);
#endif