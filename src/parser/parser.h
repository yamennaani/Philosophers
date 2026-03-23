/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 13:37:37 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 18:59:59 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "logger.h"

int		check_input(int argc, char **argv);

int		init_simulation_data(t_simulation *simulation_data, int argc,
			char **argv);
t_data	*init_program(t_simulation *sim);

void	remove_data(t_data *data, int mutex_destroy);
#endif