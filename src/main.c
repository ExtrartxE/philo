/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:06:11 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 23:48:12 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	cleanup_data(t_data *data, t_philo *philo)
{
	int	i;

	if (data->forks)
	{
		i = 0;
		while (i < data->nb_philo)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	pthread_mutex_destroy(&data->write_mutex);
	if (philo)
	{
		i = 0;
		while (i < data->nb_philo)
		{
			pthread_mutex_destroy(&philo[i].time_mutex);
			i++;
		}
		free(philo);
	}
}

static int	start_main(int argc, char **argv, t_data *data, t_philo **philo)
{
	if (argc != 5 && argc != 6)
	{
		printf("%s nb_philo ttdie tteat ttsleep [nb_must_eat]\n", argv[0]);
		return (1);
	}
	if (parse_args(argc, argv, data) != 0)
		return (1);
	if (init_data(data) != 0)
		return (1);
	if (init_philo(data, philo) != 0)
	{
		cleanup_data(data, *philo);
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;
	t_philo	*philo;

	if (start_main(argc, argv, &data, &philo) != 0)
		return (1);
	if (create_threads(&data, philo) != 0)
	{
		cleanup_data(&data, philo);
		return (1);
	}
	cleanup_data(&data, philo);
	return (0);
}
