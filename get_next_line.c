/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zahmamed <zahmamed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 09:04:57 by zahmamed          #+#    #+#             */
/*   Updated: 2026/11/30 17:12:59 by zahmamed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static void	free_stash(char **stash)
{
	free(*stash);
	*stash = NULL;
}

static char	*ft_extract_line(char **stash)
{
	char	*line;
	char	*surplus;

	line = ft_set_line(*stash);
	if (!line)
	{
		free_stash(stash);
		return (NULL);
	}
	if (ft_strlen(line) < ft_strlen(*stash))
	{
		surplus = ft_update_stash(*stash);
		if (!surplus)
		{
			free_stash(stash);
			free(line);
			return (NULL);
		}
		free(*stash);
		*stash = surplus;
		return (line);
	}
	free_stash(stash);
	return (line);
}

static char	*ft_return_lines(char **stash)
{
	char	*line;

	if (!*stash || (*stash)[0] == '\0')
	{
		free_stash(stash);
		return (NULL);
	}
	else if (ft_end_line(*stash))
	{
		return (ft_extract_line(stash));
	}
	else
	{
		line = *stash;
		*stash = NULL;
		return (line);
	}
}

static ssize_t	ft_read_and_acc(char **stash, int fd)
{
	ssize_t	rt_vl;
	char	buf[BUFFER_SIZE + 1];
	char	*str;

	rt_vl = read(fd, buf, BUFFER_SIZE);
	if (rt_vl == -1)
	{
		free_stash(stash);
		return (rt_vl);
	}
	if (rt_vl == 0)
		return (rt_vl);
	buf[rt_vl] = '\0';
	if (!*stash)
		str = ft_acc("", buf);
	else
		str = ft_acc(*stash, buf);
	if (!str)
	{
		free_stash(stash);
		return (-2);
	}
	free(*stash);
	*stash = str;
	return (rt_vl);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	ssize_t		rt;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (!ft_end_line(stash))
	{
		rt = ft_read_and_acc(&stash, fd);
		if (rt == -1 || rt == -2)
			return (NULL);
		else if (rt == 0)
			break ;
	}
	return (ft_return_lines(&stash));
}
