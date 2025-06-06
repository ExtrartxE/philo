/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:06:07 by paboute           #+#    #+#             */
/*   Updated: 2025/06/06 19:49:53 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	lock_first_fork(t_philo *philo, pthread_mutex_t *first)
{
	pthread_mutex_lock(first);
	if (is_simulation_finished(philo))
	{
		pthread_mutex_unlock(first);
		return (1);
	}
	print_message(philo, "has taken a fork");
	return (0);
}

static int	lock_second_fork(t_philo *philo, pthread_mutex_t *second)
{
	pthread_mutex_lock(second);
	if (is_simulation_finished(philo))
	{
		pthread_mutex_unlock(second);
		return (1);
	}
	print_message(philo, "has taken a fork");
	return (0);
}

static int	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	pthread_mutex_lock(&philo->time_mutex);
	philo->save_time_eat = get_time();
	pthread_mutex_unlock(&philo->time_mutex);
	first = philo->left_fork_mutex;
	second = philo->right_fork_mutex;
	if (philo->id % 2 == 0)
	{
		first = philo->right_fork_mutex;
		second = philo->left_fork_mutex;
	}
	if (lock_first_fork(philo, first))
		return (1);
	if (lock_second_fork(philo, second))
	{
		pthread_mutex_unlock(first);
		return (1);
	}
	return (0);
}

int	eat(t_philo *philo)
{
	if (take_forks(philo) != 0)
		return (1);
	pthread_mutex_lock(&philo->time_mutex);
	philo->save_time_eat = get_time();
	pthread_mutex_unlock(&philo->time_mutex);
	print_message(philo, "is eating");
	ft_break(philo->data->tteat);
	philo->nb_meal++;
	if (philo->data->nb_must_eat != -1
		&& philo->nb_meal >= philo->data->nb_must_eat)
	{
		pthread_mutex_lock(&philo->data->write_mutex);
		philo->data->finish_eat++;
		if (philo->data->finish_eat >= philo->data->nb_philo)
			philo->data->is_finish = 1;
		pthread_mutex_unlock(&philo->data->write_mutex);
	}
	pthread_mutex_unlock(philo->left_fork_mutex);
	pthread_mutex_unlock(philo->right_fork_mutex);
	return (0);
}
