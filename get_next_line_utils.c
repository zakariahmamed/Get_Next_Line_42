/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:15:40 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/30 17:31:29 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_end_line(char *buf)
{
	int		i;

	i = 0;
	if (!buf)
		return (0);
	while (buf[i])
	{
		if (buf[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

int	ft_strlen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_acc(char *s, char *d)
{
	int		i;
	int		j;
	char	*dest;

	if (!s || !d)
		return (NULL);
	dest = malloc((ft_strlen(s) + ft_strlen(d) + 1) * sizeof(char));
	if (!dest)
		return (NULL);
	i = 0;
	while (s[i])
	{
		dest[i] = s[i];
		i++;
	}
	j = 0;
	while (d[j])
		dest[i++] = d[j++];
	dest[i] = '\0';
	return (dest);
}

char	*ft_set_line(char *stash)
{
	int		index;
	int		i;
	char	*line;

	index = 0;
	while (stash[index] && stash[index] != '\n')
		index++;
	if (stash[index] != '\n')
		return (NULL);
	line = malloc((index + 2) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (i < index)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\n';
	line[i + 1] = '\0';
	return (line);
}

char	*ft_update_stash(char *stash)
{
	int		i;
	int		j;
	char	*rest;

	if (!stash)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
		return (NULL);
	i++;
	j = 0;
	while (stash[i + j])
		j++;
	rest = malloc((j + 1) * sizeof(char));
	if (!rest)
		return (NULL);
	j = 0;
	while (stash[i])
		rest[j++] = stash[i++];
	rest[j] = '\0';
	return (rest);
}
