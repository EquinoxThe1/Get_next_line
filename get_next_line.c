/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:30:10 by matduart          #+#    #+#             */
/*   Updated: 2026/12/02 13:20:09 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	stash[BUFFER_SIZE + 1];
	char		*line;
	ssize_t		red;

	line = NULL;
	while (1)
	{
		if (stash[0])
		{
			line = add_to_line(line, stash);
			if (!line)
				return (NULL);
		}
		if (check_for_newline(line))
			return (line);
		red = read(fd, stash, BUFFER_SIZE);
		if (red < 0)
		{
			free(line);
			return (NULL);
		}
		stash[red] = 0;
		if (red == 0)
			return (line);
	}
}
