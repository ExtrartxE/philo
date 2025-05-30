/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:06:07 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 13:38:54 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int take_forks(t_philo *philo)
{
    if (philo->id % 2 == 0) {
        pthread_mutex_lock(philo->left_fork_mutex);
        print_message(philo, "has taken a fork");
        pthread_mutex_lock(philo->right_fork_mutex);
        print_message(philo, "has taken a fork");
    } else {
        pthread_mutex_lock(philo->right_fork_mutex);
        print_message(philo, "has taken a fork");
        pthread_mutex_lock(philo->left_fork_mutex);
        print_message(philo, "has taken a fork");
    }
    return (0);
}

static void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork_mutex);
	pthread_mutex_unlock(philo->right_fork_mutex);
}

int	eat(t_philo *philo)
{
	take_forks(philo);
	print_message(philo, "is eating");
	philo->save_time_eat = get_time();
	ft_break(philo->data->tteat);
	philo->nb_meal++;
	release_forks(philo);
	if (philo->data->nb_must_eat != -1
	&& philo->nb_meal >= philo->data->nb_must_eat)
	{
		pthread_mutex_lock(&philo->data->write_mutex);
		philo->data->finish_eat++;
		if (philo->data->finish_eat >= philo->data->nb_philo)
			philo->data->is_finish = 1;
		pthread_mutex_unlock(&philo->data->write_mutex);
	}
	return (0);
}
