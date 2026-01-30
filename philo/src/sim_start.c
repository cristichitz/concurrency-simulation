/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_start.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 18:04:52 by cdohanic          #+#    #+#             */
/*   Updated: 2025/08/30 18:42:51 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philos.h"

int	death_check(t_philo *philo)
{
	uint64_t	time_since_meal;

	time_since_meal = get_time() - philo->last_meal_time;
	if (time_since_meal >= philo->data->die_time)
	{
		pthread_mutex_lock(&philo->data->print_mutex);
		if (!philo->data->simulation_end)
		{
			philo->data->simulation_end = 1;
			printf("%lu %d %s\n", get_time() - philo->data->start_time,
				philo->id, DED);
		}
		pthread_mutex_unlock(&philo->data->print_mutex);
		return (1);
	}
	return (0);
}

void	simulation_monitor(t_data *data)
{
	int	i;

	while (!data->simulation_end)
	{
		i = 0;
		while (i < data->num_philos)
		{
			if (death_check(&data->philos[i]))
				break ;
			i++;
		}
		if (all_full(data))
			data->simulation_end = 1;
		usleep(1000);
	}
}

static int	create_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_create(&data->threads[i], NULL,
				philosopher_routine, &data->philos[i]) != 0)
		{
			data->start_time = get_time();
			data->simulation_end = 1;
			while (i > 0)
			{
				i--;
				pthread_join(data->threads[i], NULL);
			}
			return (1);
		}
		i++;
	}
	return (0);
}

int	start_simulation(t_data *data)
{
	int	i;

	if (create_threads(data))
		return (1);
	data->start_time = get_time();
	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i].last_meal_time = data->start_time;
		i++;
	}
	simulation_monitor(data);
	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_join(data->threads[i], NULL) == -1)
			printf("Error: Thread Joining failed at index %d \n", i);
		i++;
	}
	return (0);
}

void	one_philo(t_data *data)
{
	int	i;

	data->start_time = get_time();
	data->philos->last_meal_time = get_time();
	pthread_mutex_lock(data->philos->left_fork);
	timestamp_message(data->philos, FRK);
	timestamp_message(data->philos, THK);
	while (!data->simulation_end)
	{
		i = 0;
		while (i < data->num_philos)
		{
			if (death_check(&data->philos[i]))
				break ;
			i++;
		}
		if (all_full(data))
			data->simulation_end = 1;
		usleep(1000);
	}
	pthread_mutex_unlock(data->philos->left_fork);
}
