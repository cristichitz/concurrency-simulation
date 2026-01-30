/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 15:33:57 by cdohanic          #+#    #+#             */
/*   Updated: 2026/01/06 15:34:09 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philos.h"

static void	assign_fork(t_philo *philo, int i, t_data *data)
{
	if (i % 2 == 0)
	{
		philo->left_fork = &data->forks[i];
		philo->right_fork = &data->forks[(i + 1) % data->num_philos];
	}
	else
	{
		philo->left_fork = &data->forks[(i + 1) % data->num_philos];
		philo->right_fork = &data->forks[i];
	}
}

static void	philo_default(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		philos[i].id = i + 1;
		philos[i].meals_eaten = 0;
		philos[i].last_meal_time = get_time();
		philos[i].data = data;
		assign_fork(&philos[i], i, data);
		i++;
	}
}

static void	*free_init_mem(t_data *data, t_philo *philos, int step)
{
	if (step >= 3)
		free(data->threads);
	if (step >= 2)
		free(data->forks);
	if (step >= 1 && philos)
		free(philos);
	return (NULL);
}

static int	init_mutex(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->forks[i]);
			return (1);
		}
		i++;
	}
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
	{
		i = 0;
		while (i < data->num_philos)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		return (1);
	}
	return (0);
}

t_philo	*init_data(t_data *data)
{
	t_philo	*philos;

	if (!data)
		return (NULL);
	philos = malloc(sizeof(t_philo) * data->num_philos);
	if (!philos)
		return (NULL);
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philos);
	if (!data->forks)
		return (free_init_mem(data, philos, 1));
	data->threads = malloc(sizeof(pthread_t) * data->num_philos);
	if (!data->threads)
		return (free_init_mem(data, philos, 2));
	data->philos = philos;
	data->finished_eating = 0;
	if (init_mutex(data) == 1)
		return (free_init_mem(data, philos, 3));
	philo_default(data, philos);
	return (philos);
}
