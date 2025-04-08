/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 10:46:27 by qmennen           #+#    #+#             */
/*   Updated: 2025/04/08 11:10:57 by qmennen          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-')
		return (0);
	while (str[i])
	{
		if (! (str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

static int	is_valid_number(int i, char *str)
{
	long	num;

	num = ft_atol(str);
	if (num <= 0 || (num > MAX_PHILO && i == 1) || (num > INT_MAX))
		return (0);
	return (1);
}

int	validate_input(int argc, char **argv)
{
	int	i;

	if (argc < 5 || argc > 6)
	{
		write(2, RED"Error: Invalid number of arguments\n"RESET, 44);
		return (0);
	}
	i = 1;
	while (i < argc)
	{
		if (!is_number(argv[i]))
		{
			write(2, RED"Error: Invalid argument\n"RESET, 33);
			return (0);
		}
		if (!is_valid_number(i, argv[i]))
		{
			write(2, RED"Error: Argument out of range\n"RESET, 38);
			return (0);
		}
		i++;
	}
	return (1);
}
