/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 15:19:47 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/08 13:34:52 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	on_error(t_program *p, pthread_mutex_t *f)
{
	write(2, RED "An error occurred during philo execution\n" RESET, 41);
	program_destroy(p);
	forks_destroy(f, p);
}

static int	initialize(char **argv, t_philosopher *philos, t_program *program,
	pthread_mutex_t *forks)
{
	if (!program_create(argv, program) || !forks_create(forks, program))
	{
		on_error(program, forks);
		return (0);
	}
	philos_create(philos, forks, program);
	program->philosophers = philos;
	if (!threads_create(philos, program))
	{
		on_error(program, forks);
		return (0);
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_philosopher	philos[MAX_PHILO];
	t_program		program;
	pthread_mutex_t	forks[MAX_PHILO];

	if (!validate_input(argc, argv))
	{
		printf(RED "Usage: ./philo <number_of_philosophers> <time_to_die> "
			"<time_to_eat> <time_to_sleep> "
			"[number_of_times_each_philosopher_must_eat]\n" RESET);
		return (1);
	}
	if (!initialize(argv, philos, &program, forks))
	{
		printf(RED "Error: Initialization failed\n" RESET);
		return (1);
	}
	threads_start(philos, &program);
	forks_destroy(forks, &program);
	program_destroy(&program);
	return (0);
}
