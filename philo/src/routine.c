/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 18:04:57 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/08 11:35:44 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <pthread.h>

static void	pick_fork(int even, t_philosopher *philo)
{
	if (even)
	{
		pthread_mutex_lock(philo->r_fork);
		info(philo, "has taken a fork");
		pthread_mutex_lock(philo->l_fork);
		info(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->l_fork);
		info(philo, "has taken a fork");
		pthread_mutex_lock(philo->r_fork);
		info(philo, "has taken a fork");
	}
}

void	p_sleep(t_philosopher *philo)
{
	info(philo, "is sleeping");
	acc_usleep(philo->tts);
}

void	p_eat(t_philosopher *philo)
{
	if (philo->r_fork == NULL)
	{
		pthread_mutex_lock(philo->l_fork);
		info(philo, "has taken a fork");
		acc_usleep(philo->ttd);
		pthread_mutex_unlock(philo->l_fork);
		return ;
	}
	pick_fork(philo->p_num % 2 == 0, philo);
	info(philo, "is eating");
	pthread_mutex_lock(philo->eat_mutex);
	philo->last_meal = get_time();
	philo->meal_count++;
	pthread_mutex_unlock(philo->eat_mutex);
	acc_usleep(philo->tte);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_unlock(philo->r_fork);
}

void	p_think(t_philosopher *philo)
{
	int	delay;
	int	elapsed;
	int	max;

	if (philosopher_check_dead(philo))
		return ;
	info(philo, "is thinking");
	pthread_mutex_lock(philo->eat_mutex);
	elapsed = get_time() - philo->last_meal;
	pthread_mutex_unlock(philo->eat_mutex);
	max = (philo->ttd - philo->tte) * 0.2;
	delay = max * (1.0 - (elapsed / (float) philo->ttd));
	if (delay < 0)
		delay = 0;
	else if (delay > 10)
		delay = 10;
	acc_usleep(delay);
}
