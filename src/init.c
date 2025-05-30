/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:03:46 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 16:52:00 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_and_write_mutex(t_data *data)
{
	data->is_finish = 0;
	data->finish_eat = 0;
	data->time_start = get_time();
	if (pthread_mutex_init(&data->write_mutex, NULL) != 0)
	{
		printf("Error: Failed to initialize write mutex\n");
		return (1);
	}
	return (0);
}

static int	allocate_memory_forks(t_data *data)
{
	data->forks = malloc(sizeof(pthread_mutex_t) * data->nb_philo);
	if (!data->forks)
	{
		printf("Error : Failed to allocate memory for forks\n");
		return (1);
	}
	return (0);
}

static void	clean_forks_if_error(t_data *data, int last_initialized)
{
	int	i;

	i = last_initialized;
	while (i >= 0)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i--;
	}
	free(data->forks);
}

static int	init_fork_mutex(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			printf("Error: Failed to init fork mutex %d\n", i);
			clean_forks_if_error(data, i - 1);
			return (1);
		}
		i++;
	}
	return (0);
}

int init_data(t_data *data)
{
    data->time_start = get_time();
    if (init_and_write_mutex(data) != 0)
        return (1);
    if (allocate_memory_forks(data) != 0)
    {
        pthread_mutex_destroy(&data->write_mutex);
        return (1);
    }
    if (init_fork_mutex(data) != 0)
    {
        pthread_mutex_destroy(&data->write_mutex);
        return (1);
    }
    return (0);
}
