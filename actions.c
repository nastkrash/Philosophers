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

void	pick_up_forks(t_philo *philo, pthread_mutex_t **first,
		pthread_mutex_t **second)
{
	*first = philo->next_fork;
	*second = &philo->fork;
	if (philo->data->num_philos % 2 == 0)
	{
		if (philo->id % 2 == 1)
		{
			*first = &philo->fork;
			*second = philo->next_fork;
		}
	}
	else
	{
		if (&philo->fork < philo->next_fork)
		{
			*first = &philo->fork;
			*second = philo->next_fork;
		}
	}
}

void	philosopher_eat(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	pick_up_forks(philo, &first, &second);
	pthread_mutex_lock(first);
	print_status(philo->data, philo->id, "has taken a fork");
	pthread_mutex_lock(second);
	print_status(philo->data, philo->id, "has taken a fork");
	pthread_mutex_lock(&philo->data->meal_lock);
	philo->last_meal_time = get_time_in_ms();
	pthread_mutex_unlock(&philo->data->meal_lock);
	print_status(philo->data, philo->id, "is eating");
	precise_usleep(philo->data->time_to_eat);
	pthread_mutex_lock(&philo->data->meal_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_lock);
	pthread_mutex_unlock(second);
	pthread_mutex_unlock(first);
}

void	handle_odd_delay(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->meal_lock);
	philo->data->philo_wait = (philo->data->philo_wait + 1)
		% philo->data->num_philos;
	pthread_mutex_unlock(&philo->data->meal_lock);
	if (philo->data->time_to_eat < philo->data->time_to_sleep)
		precise_usleep((philo->data->time_to_eat / 2) * 3);
	else
		precise_usleep(philo->data->time_to_eat + philo->data->time_to_sleep
			/ 2);
}

void	handle_thinking_delay(t_philo *philo)
{
	int	temp;

	pthread_mutex_lock(&philo->data->meal_lock);
	temp = philo->data->philo_wait + 1;
	pthread_mutex_unlock(&philo->data->meal_lock);
	if (philo->id == temp)
	{
		pthread_mutex_lock(&philo->data->meal_lock);
		philo->data->philo_wait = (philo->data->philo_wait + 1)
			% philo->data->num_philos;
		pthread_mutex_unlock(&philo->data->meal_lock);
		if (philo->data->time_to_eat < philo->data->time_to_sleep)
			precise_usleep(philo->data->time_to_eat * 2
				- philo->data->time_to_sleep);
		else
			precise_usleep(philo->data->time_to_eat);
	}
}

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_philos == 1)
		return (print_status(philo->data, philo->id, "has taken a fork"), NULL);
	if (philo->id % 2 == 0)
		precise_usleep(philo->data->time_to_eat / 2);
	if (philo->data->num_philos % 2 == 1
		&& philo->id == philo->data->num_philos)
		handle_odd_delay(philo);
	while (!check_stop(philo->data))
	{
		philosopher_eat(philo);
		if (check_stop(philo->data))
			break ;
		print_status(philo->data, philo->id, "is sleeping");
		precise_usleep(philo->data->time_to_sleep);
		print_status(philo->data, philo->id, "is thinking");
		if (philo->data->num_philos % 2 == 1
			&& philo->data->time_to_sleep < philo->data->time_to_eat * 2)
			handle_thinking_delay(philo);
	}
	return (NULL);
}
