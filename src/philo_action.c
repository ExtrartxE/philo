/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_action.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 13:21:36 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 23:19:22 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	sleep_and_think(t_philo *philo)
{
	print_message(philo, "is sleeping");
	ft_break(philo->data->ttsleep);
	print_message(philo, "is thinking");
}

static int	is_simulation_finished(t_philo *philo)
{
	int	finished;

	pthread_mutex_lock(&philo->data->write_mutex);
	finished = philo->data->is_finish;
	pthread_mutex_unlock(&philo->data->write_mutex);
	return (finished);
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
		if (is_simulation_finished(philo))
			break ;
		if (eat(philo) != 0)
			break ;
		if (is_simulation_finished(philo))
			break ;
		sleep_and_think(philo);
	}
	return (NULL);
}
