/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 02:41:56 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/12 02:41:58 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ft_printf/ft_printf.h"
#include <signal.h>
#include <unistd.h>

static int		g_check;

void	g_var_init(int sig)
{
	if (sig == SIGUSR1)
		g_check = 1;
}

void	bytes_generator(char c, int pid)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		g_check = 0;
		if (((c >> i) & 1) == 1)
		{
			if (kill(pid, SIGUSR1) == -1)
				exit(1);
		}
		else
		{
			if (kill(pid, SIGUSR2) == -1)
				exit(1);
		}
		while (g_check == 0)
		{
			if (kill(pid, 0) == -1)
				exit(1);
		}
		i++;
	}
}

void	bytes_sender(int pid, char *s)
{
	int	i;

	i = 0;
	while (s[i])
		bytes_generator(s[i++], pid);
}

int	main(int ac, char **av)
{
	int	i;

	i = 0;
	if (ac != 3)
	{
		ft_printf("!--Invalid input: ./client <PID> <MSG>--!\n");
		exit(1);
	}
	while (av[1][i])
	{
		if (ft_isdigit(av[1][i]) == 0)
		{
			ft_printf("!--Invalid input: ./client <PID> <MSG>--!\n");
			exit(1);
		}
		i++;
	}
	signal(SIGUSR1, g_var_init);
	bytes_sender(ft_atoi(av[1]), av[2]);
	return (0);
}
