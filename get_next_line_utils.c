/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: matduart <matduart@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 16:26:19 by matduart          #+#    #+#             */
/*   Updated: 2026/11/24 15:20:09 by matduart         ###   ########.fr       */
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

char	*add_to_line(char *buf, char *line, ssize_t red)
{
	char	*temp;
	size_t	i;
	ssize_t	j;

	temp = malloc(ft_strlen(line) + red + 1);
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
	while (j < red)
		temp[i++] = buf[j++];
	temp[i] = 0;
	free(line);
	return (temp);
}

char	*get_line(const char *holder)
{
	char	*line;
	int		i;

	i = 0;
	if (!holder || !holder[0])
		return (NULL);
	while (holder[i] && holder[i] != '\n')
		i++;
	if (holder[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	line[i] = 0;
	while (--i >= 0)
		line[i] = holder[i];
	return (line);
}

char	*trim_holder(char *holder)
{
	char	*trim;
	int		i;
	int		j;

	i = 0;
	while (holder && holder[i] && holder[i] != '\n')
		i++;
	if (!holder || !holder[i] || !holder[i + 1])
	{
		free(holder);
		return (NULL);
	}
	trim = malloc(ft_strlen(holder) - i);
	if (trim)
	{
		j = 0;
		while (holder[++i])
			trim[j++] = holder[i];
		trim[j] = 0;
	}
	free(holder);
	return (trim);
}
