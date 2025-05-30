/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:20:00 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 16:50:01 by paboute          ###   ########.fr       */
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

void	*supervising_death(void *arg)
{
	t_philo	*philo;
	long	last_eat_time;

	philo = (t_philo *)arg;
	while (1)
	{
		pthread_mutex_lock(&philo->data->write_mutex);
		if (philo->data->is_finish)
		{
			pthread_mutex_unlock(&philo->data->write_mutex);
			break ;
		}
		last_eat_time = philo->save_time_eat;  // Lecture sécurisée
		pthread_mutex_unlock(&philo->data->write_mutex);
		
		if (get_time() - last_eat_time > philo->data->ttdie)
		{
			print_message(philo, "died");
			pthread_mutex_lock(&philo->data->write_mutex);
			philo->data->is_finish = 1;
			pthread_mutex_unlock(&philo->data->write_mutex);
			break ;
		}
		usleep(1000);  // Plus efficace que ft_break(1)
	}
	return (NULL);
}

int create_threads(t_data *data, t_philo *philo)
{
    int i;

    i = 0;
    while (i < data->nb_philo)
    {
        if (pthread_create(&philo[i].thread_id, NULL, action_of_philo, &philo[i]) != 0)
        {
            printf("Error: Failed to create thread for philosopher %d\n", i);
            return (1);
        }
        if (pthread_create(&philo[i].thread_check_id, NULL, supervising_death, &philo[i]) != 0)
        {
            printf("Error: Failed to create supervisor thread for philosopher %d\n", i);
            return (1);
        }
        i++;
    }
    wait_all_threads(data, philo);
    return (0);
}
