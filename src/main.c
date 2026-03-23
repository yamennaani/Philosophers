/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yalnaani <yalnaani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 13:29:52 by yalnaani          #+#    #+#             */
/*   Updated: 2025/05/19 18:59:17 by yalnaani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../shared/shared.h"
#include "core/core.h"
#include "parser/parser.h"

t_data	*set_program(int argc, char **argv, t_simulation *simulation)
{
	int		error;
	t_data	*data;

	error = check_input(argc, argv);
	if (error != TRUST_ME)
	{
		log_error(error);
		return (NULL);
	}
	error = init_simulation_data(simulation, argc, argv);
	if (error != TRUST_ME)
	{
		log_error(error);
		return (NULL);
	}
	data = init_program(simulation);
	if (data == NULL)
	{
		log_error(INIT_ERROR);
		return (NULL);
	}
	return (data);
}

int	run_program(t_data *data)
{
	if (create_program_threads(data) != TRUST_ME)
	{
		log_error(THREAD_ERROR);
		remove_data(data, data->simulation->counts);
		return (THREAD_ERROR);
	}
	if (join_threads(data) != TRUST_ME)
	{
		log_error(THREAD_ERROR);
		remove_data(data, data->simulation->counts);
		return (THREAD_ERROR);
	}
	return (TRUST_ME);
}

int	main(int argc, char **argv)
{
	t_simulation	simulation;
	t_data			*data;

	data = set_program(argc, argv, &simulation);
	if (data == NULL)
		return (1);
	if (run_program(data) != TRUST_ME)
		return (1);
	remove_data(data, data->simulation->counts);
	return (0);
}
