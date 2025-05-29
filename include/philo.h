/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 17:06:20 by paboute           #+#    #+#             */
/*   Updated: 2025/05/29 12:04:32 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <string.h>
# include <sys/time.h>

# define DIED 0
# define EAT 1
# define OTHER 2

typedef struct s_data
{
	int				nb_philo;
	int				ttdie;
	int				tteat;
	int				ttsleep;
	int				nb_must_eat;
	int				is_finish;
	int				finish_eat;
	long			time_start;
	pthread_mutex_t	write_mutex;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	*forks;
}	t_data;

typedef struct s_philo
{
	int				id;
	int				nb_meal;
	long			save_time_eat;
	pthread_t		thread_id;
	pthread_t		thread_check_id;
	pthread_mutex_t	*left_fork_mutex;
	pthread_mutex_t	*right_fork_mutex;
	t_data			*data;
}	t_philo;

// init_philo.c
int		init_philo(t_data *data, t_philo **philo);

// init.c
int		init_data(t_data *data);

// parsing.c
int		parse_args(int argc, char **argv, t_data *data);

// philo_action.c
void	*action_of_philo(void *arg);
void	sleep_and_think(t_philo *philo);
int		eat(t_philo *philo);
//thread.c 
int		create_threads(t_data *data, t_philo *philo);
void	wait_all_threads(t_data *data, t_philo *philo);
void	*supervising_death(void *arg);

// utils.c
int		ft_atoi(char *str);
long	get_time(void);
void	ft_break(int ms);
void	print_message(t_philo *philo, char *message);

#endif
