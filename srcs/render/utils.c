/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlesieur <dlesieur@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 14:05:28 by dlesieur          #+#    #+#             */
/*   Updated: 2025/10/21 20:01:09 by dlesieur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_render.h"
#include "ft_stdio.h"
#include <unistd.h>
#include <sys/time.h>

/*
** Both effects print through ft_printf, so they flush ft_printf's own stdout
** buffer (ft_fflush), not the C library's: fflush(stdout) left each frame in
** the libft buffer, invisible until the next newline. Delays are in
** milliseconds; they used to be passed to sleep(), so a 35 ms typewriter
** waited 35 s per character.
*/
void	ft_typewriter_effect(const char *text, int delay_ms)
{
	int	i;

	if (!text)
		return ;
	i = 0;
	while (text[i])
	{
		ft_printf("%c", text[i]);
		ft_fflush(STDOUT_FILENO);
		usleep((useconds_t)delay_ms * 1000);
		i++;
	}
}

void	ft_print_loading_spinner(int duration_ms)
{
	const char	*spinner;
	int			elapsed;
	int			frame;

	spinner = "|/-\\";
	elapsed = 0;
	frame = 0;
	while (elapsed < duration_ms)
	{
		ft_printf("\r%c", spinner[frame % 4]);
		ft_fflush(STDOUT_FILENO);
		usleep(100000);
		elapsed += 100;
		frame++;
	}
	ft_printf("\r \r");
	ft_fflush(STDOUT_FILENO);
}
