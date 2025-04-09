/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   program.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 17:56:37 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/09 14:01:47 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*program_monitor(void *param)
{
	t_program	*program;

	program = (t_program *)param;
	sync_start(program->start_time + 1);
	while (1)
	{
		if (philosopher_has_starved(program)
			|| philosopher_count_meals(program))
			break ;
		usleep(50);
	}
	return (0);
}

int	philosopher_count_meals(t_program *program)
{
	int	i;
	int	flag;

	if (program->meal_count < 0)
		return (0);
	i = 0;
	flag = 1;
	while (i < program->num_philos)
	{
		pthread_mutex_lock(&program->philosophers[i].eat_mutex);
		if (program->philosophers[i].meal_count < program->meal_count)
			flag = 0;
		pthread_mutex_unlock(&program->philosophers[i].eat_mutex);
		i++;
	}
	if (flag)
	{
		pthread_mutex_lock(&(program->dead_mutex));
		program->died = 1;
		pthread_mutex_unlock(&(program->dead_mutex));
	}
	return (flag);
}

int	philosopher_has_starved(t_program *program)
{
	int				i;
	int				diff;

	i = 0;
	diff = 0;
	while (i < program->num_philos)
	{
		pthread_mutex_lock(&program->philosophers[i].eat_mutex);
		diff = get_time() - program->philosophers[i].last_meal;
		pthread_mutex_unlock(&program->philosophers[i].eat_mutex);
		if (diff >= program->time_to_die)
		{
			info(&program->philosophers[i], "died");
			pthread_mutex_lock(&program->dead_mutex);
			*(program->philosophers[i].is_dead) = 1;
			pthread_mutex_unlock(&program->dead_mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

int	program_create(char **args, t_program *program)
{
	int	e;

	e = 0;
	program->num_philos = ft_atoi(args[1]);
	program->time_to_die = ft_atoi(args[2]);
	program->time_to_eat = ft_atoi(args[3]);
	program->time_to_sleep = ft_atoi(args[4]);
	program->died = 0;
	if (args[5])
		program->meal_count = ft_atoi(args[5]);
	else
		program->meal_count = -1;
	e += pthread_mutex_init(&(program->log_mutex), NULL);
	e += pthread_mutex_init(&(program->eat_mutex), NULL);
	e += pthread_mutex_init(&(program->dead_mutex), NULL);
	e += pthread_mutex_init(&(program->sync_mutex), NULL);
	return (e == 0);
}

void	program_destroy(t_program *program)
{
	pthread_mutex_destroy(&(program->log_mutex));
	pthread_mutex_destroy(&(program->eat_mutex));
	pthread_mutex_destroy(&(program->dead_mutex));
	pthread_mutex_destroy(&(program->sync_mutex));
}
