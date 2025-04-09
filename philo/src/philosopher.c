/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 16:28:19 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/09 13:59:27 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	philos_create(t_philosopher *philos, pthread_mutex_t *forks,
	t_program *program)
{
	int	i;

	i = -1;
	while ((++i) < program->num_philos)
	{
		philos[i].p_num = i + 1;
		philos[i].is_dead = &(program->died);
		philos[i].num_philos = program->num_philos;
		philos[i].log_mutex = &(program->log_mutex);
		pthread_mutex_init(&philos[i].eat_mutex, NULL);
		philos[i].dead_mutex = &(program->dead_mutex);
		philos[i].sync_mutex = &(program->sync_mutex);
		philos[i].meal_count = 0;
		philos[i].start_time = 0;
		philos[i].last_meal = 0;
		philos[i].tte = program->time_to_eat;
		philos[i].ttd = program->time_to_die;
		philos[i].tts = program->time_to_sleep;
		philos[i].l_fork = &forks[i];
		philos[i].program = program;
		if (i > 0 && program->num_philos > 1)
			philos[i].r_fork = &forks[i - 1];
		else if (program->num_philos > 1)
			philos[i].r_fork = &forks[program->num_philos - i - 1];
	}
}

int	philosopher_check_dead(t_philosopher *philo)
{
	pthread_mutex_lock(philo->dead_mutex);
	if (*(philo->is_dead))
	{
		pthread_mutex_unlock(philo->dead_mutex);
		return (1);
	}
	pthread_mutex_unlock(philo->dead_mutex);
	return (0);
}

static void	*single_philo(t_philosopher *philo)
{
	pthread_mutex_lock(philo->l_fork);
	info(philo, "has taken a fork");
	acc_usleep(philo->ttd);
	pthread_mutex_unlock(philo->l_fork);
	return (0);
}

void	*philosopher_routine(void *param)
{
	t_philosopher	*philo;

	philo = (t_philosopher *) param;
	pthread_mutex_lock(&philo->eat_mutex);
	philo->last_meal = get_time() + philo->num_philos;
	pthread_mutex_unlock(&philo->eat_mutex);
	sync_start(philo->start_time);
	if (philo->program->meal_count == 0)
		return (0);
	if (philo->num_philos == 1)
		return (single_philo(philo));
	if (philo->p_num % 2 == 0)
		acc_usleep(1);
	while (!philosopher_check_dead(philo))
	{
		p_eat(philo);
		p_sleep(philo);
		p_think(philo);
	}
	return (0);
}
