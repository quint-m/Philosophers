/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   system.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:40:42 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/09 11:45:03 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	on_error(t_program *p, pthread_mutex_t *f)
{
	write(2, RED "An error occurred during philo execution\n" RESET, 41);
	program_destroy(p);
	forks_destroy(f, p);
}
