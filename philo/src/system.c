/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   system.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:40:42 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/09 14:10:20 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_all(t_program *p, pthread_mutex_t *f)
{
	int	i;

	i = -1;
	while (++i < p->num_philos)
		pthread_mutex_destroy(&p->philosophers[i].eat_mutex);
	forks_destroy(f, p);
	program_destroy(p);
}

void	on_error(t_program *p, pthread_mutex_t *f)
{
	write(2, RED "An error occurred during philo execution\n" RESET, 41);
	destroy_all(p, f);
}
