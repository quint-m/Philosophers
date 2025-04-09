/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 16:31:27 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/09 13:51:12 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(char *s)
{
	unsigned long long int	result;
	int						i;

	result = 0;
	i = 0;
	while (s[i])
	{
		result *= 10;
		result += (s[i] - '0');
		if (result > INT_MAX)
			return (-1);
		i++;
	}
	return ((int) result);
}

/**
 * Get time in milliseconds
 */
int	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) < 0)
	{
		printf(RED"gettime error\n"RESET);
	}
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	info(t_philosopher *philo, char *msg)
{
	int	time;

	pthread_mutex_lock(philo->log_mutex);
	time = get_time();
	if (!philosopher_check_dead(philo))
		printf("%i %i %s\n", (time - philo->start_time),
			philo->p_num, msg);
	pthread_mutex_unlock(philo->log_mutex);
}

/**
 * Sleep for u_sec milliseconds
 */
int	acc_usleep(size_t m_sec)
{
	size_t	start;

	start = get_time();
	while ((get_time() - start) < m_sec)
		usleep(500);
	return (0);
}

void	sync_start(int start)
{
	while (get_time() < start)
	{
		usleep(100);
	}
}
