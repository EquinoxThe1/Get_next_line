/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:30:10 by matduart          #+#    #+#             */
/*   Updated: 2026/11/24 15:18:20 by matduart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*holder;
	char		*line;
	char		*buf;
	ssize_t		red;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	red = 1;
	while (red > 0 && !check_for_newline(holder))
	{
		red = read(fd, buf, BUFFER_SIZE);
		if (red > 0)
			holder = add_to_line(buf, holder, red);
	}
	free(buf);
	if (red < 0)
	{
		free(holder);
		holder = NULL;
		return (NULL);
	}
	line = get_line(holder);
	holder = trim_holder(holder);
	return (line);
}
