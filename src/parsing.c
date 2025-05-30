/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:03:42 by paboute           #+#    #+#             */
/*   Updated: 2025/05/30 13:50:07 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_positive_nb(int nb, char *error_msg)
{
	if (nb <= 0)
	{
		printf("Error: %s must be positive int\n", error_msg);
		return (0);
	}
	return (1);
}

static int	convert_args(char **argv, t_data *data)
{
	data->nb_philo = ft_atoi(argv[1]);
	if (!is_positive_nb(data->nb_philo, "Number of philosophers"))
		return (1);

	data->ttdie = ft_atoi(argv[2]);
	if (!is_positive_nb(data->ttdie, "Time to die"))
		return (1);

	data->tteat = ft_atoi(argv[3]);
	if (!is_positive_nb(data->tteat, "Time to eat"))
		return (1);

	data->ttsleep = ft_atoi(argv[4]);
	if (!is_positive_nb(data->ttsleep, "Time to sleep"))
		return (1);

	return (0);
}

static int	sixth_arg(int argc, char **argv, t_data *data)
{
	if (argc == 6)
	{
		data->nb_must_eat = ft_atoi(argv[5]);
		if (!is_positive_nb(data->nb_must_eat, "Number of meals"))
			return (1);
	}
	else
		data->nb_must_eat = -1;
	return (0);
}


int	parse_args(int argc, char **argv, t_data *data)
{
	if (convert_args(argv, data) != 0)
		return (1);
	if (sixth_arg(argc, argv, data) != 0)
		return (1);
	return (0);
}
