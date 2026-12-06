/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mateus <mateus@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:26:19 by matduart          #+#    #+#             */
/*   Updated: 2026/12/06 16:39:07 by mateus           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str && str[len])
		len++;
	return (len);
}

int	check_for_newline(const char *line)
{
	size_t	i;

	i = 0;
	while (line && line[i])
	{
		if (line[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

size_t	piece_len(const char *stash)
{
	size_t	len;

	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	return (len);
}

void	cut_stash(char *stash)
{
	size_t	n;
	size_t	i;

	n = piece_len(stash);
	i = 0;
	while (stash[n + i])
	{
		stash[i] = stash[n + i];
		i++;
	}
	stash[i] = 0;
}

char	*add_to_line(char *line, char *stash)
{
	char	*temp;
	size_t	len;
	size_t	i;
	size_t	j;

	len = piece_len(stash);
	temp = malloc(ft_strlen(line) + len + 1);
	if (!temp)
	{
		free(line);
		return (NULL);
	}
	i = 0;
	while (line && line[i])
	{
		temp[i] = line[i];
		i++;
	}
	j = 0;
	while (j < len)
		temp[i++] = stash[j++];
	temp[i] = 0;
	free(line);
	cut_stash(stash);
	return (temp);
}
