/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 08:29:34 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/18 14:31:15 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

int	read_var(pthread_mutex_t *lock, int *var)
{
	int	result;

	pthread_mutex_lock(lock);
	result = *var;
	pthread_mutex_unlock(lock);
	return (result);
}

void	write_var(pthread_mutex_t *lock, int *var, int new_value)
{
	pthread_mutex_lock(lock);
	*var = new_value;
	pthread_mutex_unlock(lock);
}
