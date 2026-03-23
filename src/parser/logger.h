/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 19:03:06 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 18:52:44 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LOGGER_H
# define LOGGER_H

# include "../../shared/shared.h"
# include "../utils/utils.h"

void	log_error(int error_code);

void	log_state(t_philo *philo, long time, t_state current_state);
void	log_state_free(t_philo *philo, long time, t_state current_state);
#endif