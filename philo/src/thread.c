/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 17:22:43 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/08 11:04:46 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	threads_create(t_philosopher *philos, t_program *program)
{
	int	i;
	int	err;

	i = 0;
	err = 0;
	program->start_time = get_time() + program->num_philos;
	while (i < program->num_philos)
	{
		philos[i].start_time = program->start_time;
		err += pthread_create(&(philos[i].thread), NULL,
				philosopher_routine, (void *)&philos[i]);
		if (err != 0)
			return (err);
		i++;
	}
	err += pthread_create(&((*program).thread), NULL, program_monitor, program);
	return (err == 0);
}

void	threads_start(t_philosopher *philos, t_program *program)
{
	int	i;

	i = 0;
	while (i < program->num_philos)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	pthread_join((*program).thread, NULL);
}
