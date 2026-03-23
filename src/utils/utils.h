/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 19:25:06 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 19:25:08 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "../../shared/shared.h"
# include "utils.h"
# include <unistd.h>

void	ft_bzero(void *s, size_t n);

void	*ft_calloc(size_t nitems, size_t size);

int		ft_atoi(char const *str);

size_t	ft_strlen(const char *s);

void	ft_putstr_fd(char *s, int fd);

long	get_time(void);

int		ft_isnum(char *str);

int		read_var(pthread_mutex_t *lock, int *var);

void	write_var(pthread_mutex_t *lock, int *var, int new_value);

#endif