/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anakrash <anakrash@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 20:20:48 by anakrash          #+#    #+#             */
/*   Updated: 2025/04/04 23:11:03 by anakrash         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_fork_mutexes(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->num_philos)
	{
		if (pthread_mutex_init(&data->philos[i].fork, NULL) != 0)
		{
			destroy_fork_mutexes(data, i);
			return (1);
		}
	}
	return (0);
}

int	init_control_mutexes(t_data *data)
{
	if (pthread_mutex_init(&data->stop_lock, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&data->meal_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&data->stop_lock);
		return (1);
	}
	if (pthread_mutex_init(&data->print_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&data->stop_lock);
		pthread_mutex_destroy(&data->meal_lock);
		return (1);
	}
	return (0);
}

void	destroy_fork_mutexes(t_data *data, int count)
{
	int	i;

	i = count;
	while (--i >= 0)
		pthread_mutex_destroy(&data->philos[i].fork);
}

int	init_mutexes(t_data *data)
{
	if (init_fork_mutexes(data) != 0)
		return (1);
	if (init_control_mutexes(data) != 0)
	{
		destroy_fork_mutexes(data, data->num_philos);
		return (1);
	}
	return (0);
}
