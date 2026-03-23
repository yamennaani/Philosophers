/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 14:34:08 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 19:01:44 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "m_parser.h"
#include <stdlib.h>

t_data	*new_data(t_simulation *simulation)
{
	t_data	*ptr;

	ptr = (t_data *)ft_calloc(1, sizeof(t_data));
	if (!ptr)
		return (NULL);
	ptr->simulation = simulation;
	ptr->philos = NULL;
	ptr->forks = NULL;
	return (ptr);
}

void	remove_data(t_data *data, int mutex_destroy)
{
	int	i;

	if (data == NULL)
		return ;
	if (data->philos != NULL)
	{
		free(data->philos);
		data->philos = NULL;
	}
	if (data->forks != NULL)
	{
		if (mutex_destroy > 0)
		{
			i = -1;
			while (++i < mutex_destroy)
				pthread_mutex_destroy(&data->forks[i]);
		}
		free(data->forks);
		data->forks = NULL;
	}
	free(data);
}
