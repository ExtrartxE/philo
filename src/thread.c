/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:20:00 by paboute           #+#    #+#             */
/*   Updated: 2025/05/31 00:53:08 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	wait_all_threads(t_data *data, t_philo *philo)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		pthread_join(philo[i].thread_id, NULL);
		i++;
	}
	i = 0;
	while (i < data->nb_philo)
	{
		pthread_join(philo[i].thread_check_id, NULL);
		i++;
	}
}

static int	check_philo_death(t_philo *philo)
{
	long	last_eat_time;
	long	current_time;

	pthread_mutex_lock(&philo->time_mutex);
	last_eat_time = philo->save_time_eat;
	pthread_mutex_unlock(&philo->time_mutex);
	current_time = get_time();
	if ((current_time - last_eat_time) > philo->data->ttdie + 1)
	{
		pthread_mutex_lock(&philo->data->write_mutex);
		if (philo->data->is_finish == 0)
		{
			printf("%ld %d died\n",
				current_time - philo->data->time_start, philo->id + 1);
			philo->data->is_finish = 1;
		}
		pthread_mutex_unlock(&philo->data->write_mutex);
		return (1);
	}
	return (0);
}

void	*supervising_death(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		pthread_mutex_lock(&philo->data->write_mutex);
		if (philo->data->is_finish == 1)
		{
			pthread_mutex_unlock(&philo->data->write_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->data->write_mutex);
		if (check_philo_death(philo))
			break ;
		usleep(500);
	}
	return (NULL);
}

int	create_threads(t_data *data, t_philo *philo)
{
	int	i;

	i = 0;
	data->time_start = get_time();
	while (i < data->nb_philo)
	{
		pthread_mutex_lock(&philo[i].time_mutex);
		philo[i].save_time_eat = data->time_start;
		pthread_mutex_unlock(&philo[i].time_mutex);
		if (pthread_create(&philo[i].thread_id,
				NULL, action_of_philo, &philo[i]) != 0)
		{
			printf("Error: Failed to create thread %d\n", i);
			return (1);
		}
		if (pthread_create(&philo[i].thread_check_id,
				NULL, supervising_death, &philo[i]) != 0)
		{
			printf("Error: Failed with thread %d\n", i);
			return (1);
		}
		i++;
	}
	wait_all_threads(data, philo);
	return (0);
}
