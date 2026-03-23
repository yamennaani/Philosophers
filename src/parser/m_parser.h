/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_parser.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 13:38:37 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 19:00:59 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef M_PARSER_H
# define M_PARSER_H

# include "../../shared/shared.h"
# include "../utils/utils.h"

t_data	*new_data(t_simulation *simulation);
void	remove_data(t_data *data, int mutex_destroy);
#endif