/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:07:30 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 16:13:12 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_message(t_philo *philo, char *message)
{
	long	time;

	time = 0;
	pthread_mutex_lock(&philo->data->write_mutex);
	if (!philo->data->is_finish)
	{
		time = get_time() - philo->data->time_start;
		printf("%ld %d %s\n", time, philo->id + 1, message);
	}
	pthread_mutex_unlock(&philo->data->write_mutex);
}

long	get_time(void)
{
	struct timeval	tv;
	long			ms;

	gettimeofday(&tv, NULL);
	ms = tv.tv_sec * 1000;
	ms += tv.tv_usec / 1000;
	return (ms);
}

int	ft_atoi(char *str)
{
	int	i;
	int	result;

	i = 0;
	result = 0;
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'
		|| str[i] == '\r' || str[i] == '\f' || str[i] == '\v')
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
		return (-1);
	if (!str[i] || str[i] < '0' || str[i] > '9')
		return (-1);
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (result > (2147483647 - (str[i] - '0')) / 10)
			return (-1);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0')
		return (-1);
	return (result);
}

void	ft_break(int ms)
{
	long	start;
	long	elapsed;

	start = get_time();
	while ((elapsed = get_time() - start) < ms)
	{
		if (ms - elapsed > 10)
			usleep(1000);
		else
			usleep(100);  // Plus précis pour les dernières millisecondes
	}
}
