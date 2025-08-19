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

int	check_philosopher_death(t_data *data, int i, long long now)
{
	int	is_dead;

	is_dead = 0;
	pthread_mutex_lock(&data->meal_lock);
	if (now - data->philos[i].last_meal_time > data->time_to_die)
	{
		print_status(data, data->philos[i].id, "died");
		stop_simulation(data);
		is_dead = 1;
	}
	pthread_mutex_unlock(&data->meal_lock);
	return (is_dead);
}

int	check_meals_complete(t_data *data)
{
	int	i;
	int	all_complete;

	i = 0;
	all_complete = 1;
	pthread_mutex_lock(&data->meal_lock);
	while (i < data->num_philos)
	{
		if (data->philos[i].meals_eaten < data->must_eat_count)
		{
			all_complete = 0;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&data->meal_lock);
	if (all_complete)
		stop_simulation(data);
	return (all_complete);
}

void	*monitor_routine(void *arg)
{
	t_data		*data;
	int			i;
	long long	now;

	data = arg;
	while (!check_stop(data))
	{
		i = 0;
		while (i < data->num_philos)
		{
			now = get_time_in_ms();
			if (check_philosopher_death(data, i, now))
				return (NULL);
			i++;
		}
		if (data->must_eat_count != -1 && check_meals_complete(data))
			return (NULL);
		usleep(500);
	}
	return (NULL);
}
