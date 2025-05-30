/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_action.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 13:21:36 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 13:21:37 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	sleep_and_think(t_philo *philo)
{
	print_message(philo, "is sleeping");
	ft_break(philo->data->ttsleep);
	print_message(philo, "is thinking");
}

void	*action_of_philo(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->nb_philo == 1)
	{
		print_message(philo, "has taken a fork");
		ft_break(philo->data->ttdie);
		return (NULL);
	}
	while (1)
	{
		pthread_mutex_lock(&philo->data->write_mutex);
		if (philo->data->is_finish)
		{
			pthread_mutex_unlock(&philo->data->write_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->data->write_mutex);
		if (eat(philo) != 0)
			break ;
		pthread_mutex_lock(&philo->data->write_mutex);
		if (philo->data->is_finish)
		{
			pthread_mutex_unlock(&philo->data->write_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->data->write_mutex);
		sleep_and_think(philo);
	}
	return (NULL);
}
