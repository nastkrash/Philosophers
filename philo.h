/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anakrash <anakrash@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 20:20:52 by anakrash          #+#    #+#             */
/*   Updated: 2025/04/05 14:48:55 by anakrash         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <math.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define INT_MAX 2147483647
# define INT_MIN -2147483648

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	int				meals_eaten;
	long long		last_meal_time;
	pthread_mutex_t	fork;
	pthread_mutex_t	*next_fork;
	struct s_data	*data;
}					t_philo;

typedef struct s_data
{
	int				num_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat_count;
	pthread_mutex_t	stop_lock;
	int				stop;
	long long		start_time;
	// Protects the stop flag (termination signal)
	pthread_mutex_t	meal_lock;
	int				philo_wait;
	// Protects meal tracking (last_meal_time and meals_eaten)
	pthread_mutex_t	print_lock;
	struct s_philo	*philos;
}					t_data;

int					init_data(int argc, char **argv, t_data *data);
int					init_philosophers(t_data *data);
void				*philosopher_routine(void *arg);
void				*monitor_routine(void *arg);
long long			get_time_in_ms(void);
void				print_status(t_data *data, int id, char *status);
void				stop_simulation(t_data *data);
int					init_mutexes(t_data *data);
void				cleanup(t_data *data);
void				philosopher_eat(t_philo *philo);
int					check_stop(t_data *data);
void				precise_usleep(long long time_in_ms);
int					ft_atoi(const char *str);
void				cleanup(t_data *data);
void				cleanup_philo_init(t_data *data, int forks_initialized);
void				destroy_fork_mutexes(t_data *data, int count);
int					init_mutexes(t_data *data);

#endif