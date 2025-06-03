/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:06:02 by paboute           #+#    #+#             */
/*   Updated: 2025/05/31 00:10:28 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	allocate_philosophers(t_data *data, t_philo **philo)
{
	*philo = malloc(sizeof(t_philo) * data->nb_philo);
	if (!*philo)
	{
		printf("Error : Failed to allocate memory for philosophers\n");
		return (1);
	}
	return (0);
}

static void	init_philosopher_data(t_philo *philo, t_data *data, int i)
{
	philo[i].id = i;
	philo[i].nb_meal = 0;
	philo[i].save_time_eat = get_time();
	philo[i].data = data;
	philo[i].left_fork_mutex = &data->forks[i];
	philo[i].right_fork_mutex = &data->forks[(i + 1) % data->nb_philo];
	pthread_mutex_init(&philo[i].time_mutex, NULL);
}

int	init_philo(t_data *data, t_philo **philo)
{
	int	i;

	i = 0;
	if (allocate_philosophers(data, philo) != 0)
		return (1);
	while (i < data->nb_philo)
	{
		init_philosopher_data(*philo, data, i);
		i++;
	}
	return (0);
}
