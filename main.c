/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anakrash <anakrash@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 20:20:44 by anakrash          #+#    #+#             */
/*   Updated: 2025/04/05 15:05:03 by anakrash         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_philo_basic_data(t_philo *philo, t_data *data, int i)
{
	philo->id = i + 1;
	philo->meals_eaten = 0;
	philo->data = data;
	philo->last_meal_time = data->start_time;
}

int	init_philosophers(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->num_philos);
	if (!data->philos)
		return (1);
	if (init_mutexes(data) != 0)
		return (free(data->philos), 1);
	i = -1;
	data->start_time = get_time_in_ms();
	while (++i < data->num_philos)
	{
		init_philo_basic_data(&data->philos[i], data, i);
		if (data->num_philos % 2 == 0)
		{
			if (i % 2)
				data->philos[i].next_fork = &data->philos[i - 1].fork;
			else
				data->philos[i].next_fork = &data->philos[i + 1].fork;
		}
		else
			data->philos[i].next_fork = &data->philos[(i + 1)
				% data->num_philos].fork;
	}
	return (0);
}

int	create_threads(t_data *data, pthread_t *monitor_thread)
{
	int	i;

	i = -1;
	while (++i < data->num_philos)
	{
		if (pthread_create(&data->philos[i].thread, NULL, philosopher_routine,
				&data->philos[i]) != 0)
			break ;
	}
	if (i != data->num_philos || pthread_create(monitor_thread, NULL,
			monitor_routine, data) != 0)
	{
		stop_simulation(data);
		while (--i >= 0)
			pthread_join(data->philos[i].thread, NULL);
		return (cleanup(data), 1);
	}
	return (0);
}

int	init_data(int argc, char **argv, t_data *data)
{
	if (argc < 5 || argc > 6)
		return (printf("Error: wrong number of arguments\n"), 1);
	data->num_philos = ft_atoi(argv[1]);
	data->philo_wait = data->num_philos - 1;
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->stop = 0;
	if (argc == 6)
		data->must_eat_count = ft_atoi(argv[5]);
	else
		data->must_eat_count = -1;
	if (data->num_philos < 1 || data->time_to_die < 0 || data->time_to_eat < 0
		|| data->time_to_sleep < 0 || (argc == 6 && data->must_eat_count < 0))
		return (printf("Error: invalid arguments\n"), 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data		data;
	pthread_t	monitor_thread;
	int			i;

	if (init_data(argc, argv, &data) != 0 || init_philosophers(&data) != 0
		|| create_threads(&data, &monitor_thread) != 0)
		return (1);
	i = -1;
	while (++i < data.num_philos)
		pthread_join(data.philos[i].thread, NULL);
	pthread_join(monitor_thread, NULL);
	return (cleanup(&data), 0);
}
