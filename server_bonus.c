/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 03:35:32 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/13 03:35:33 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "ft_printf/ft_printf.h"
#include <signal.h>
#include <unistd.h>

static int	g_client_pid;

void	signal_handler(int sig, siginfo_t *info, void *context)
{
	static int	i;
	static char	c;

	(void)context;
	if (g_client_pid != info->si_pid)
	{
		g_client_pid = info->si_pid;
		i = 0;
		c = 0;
	}
	if (sig == SIGUSR1)
		c |= 1 << i;
	i++;
	if (i == 8)
	{
		if (c == '\0')
			kill(info->si_pid, SIGUSR2);
		ft_putchar_fd(c, 1);
		i = 0;
		c = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	s;

	s.sa_sigaction = signal_handler;
	s.sa_flags = SA_SIGINFO;
	ft_printf("The PID is %d\n", getpid());
	sigemptyset(&s.sa_mask);
	sigaction(SIGUSR1, &s, NULL);
	sigaction(SIGUSR2, &s, NULL);
	while (1)
		pause();
	return (0);
}
