/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:06:07 by paboute           #+#    #+#             */
/*   Updated: 2025/05/31 00:56:56 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_simulation_finished(t_philo *philo)
{
	int	finished;

	pthread_mutex_lock(&philo->data->write_mutex);
	finished = philo->data->is_finish;
	pthread_mutex_unlock(&philo->data->write_mutex);
	return (finished);
}

static int	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first, *second;
	
	// Toujours prendre les fourchettes dans le même ordre pour éviter les deadlocks
	if (philo->left_fork_mutex < philo->right_fork_mutex)
	{
		first = philo->left_fork_mutex;
		second = philo->right_fork_mutex;
	}
	else
	{
		first = philo->right_fork_mutex;
		second = philo->left_fork_mutex;
	}
	
	pthread_mutex_lock(first);
	if (is_simulation_finished(philo) == 1)
	{
		pthread_mutex_unlock(first);
		return (1);
	}
	print_message(philo, "has taken a fork");
	
	pthread_mutex_lock(second);
	if (is_simulation_finished(philo) == 1)
	{
		pthread_mutex_unlock(second);
		pthread_mutex_unlock(first);
		return (1);
	}
	print_message(philo, "has taken a fork");
	return (0);
}

static void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork_mutex);
	pthread_mutex_unlock(philo->right_fork_mutex);
}

int	eat(t_philo *philo)
{
	int	finish;

	finish = take_forks(philo);
	if (finish != 0)
		return (1);
	pthread_mutex_lock(&philo->time_mutex);
	philo->save_time_eat = get_time();
	pthread_mutex_unlock(&philo->time_mutex);
	print_message(philo, "is eating");
	ft_break(philo->data->tteat);
	philo->nb_meal++;
	if (philo->data->nb_must_eat != -1)
	{
		if (philo->nb_meal >= philo->data->nb_must_eat)
		{
			pthread_mutex_lock(&philo->data->write_mutex);
			philo->data->finish_eat++;
			if (philo->data->finish_eat >= philo->data->nb_philo)
				philo->data->is_finish = 1;
			pthread_mutex_unlock(&philo->data->write_mutex);
		}
	}
	release_forks(philo);
	return (0);
}
