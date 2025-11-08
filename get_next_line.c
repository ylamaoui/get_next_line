/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ylamaoui <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 20:10:28 by ylamaoui          #+#    #+#             */
/*   Updated: 2025/11/08 10:16:00 by ylamaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == ((unsigned char)c))
		{
			return ((char *)s);
		}
		s++;
	}
	if (*s == (unsigned char)c)
		return ((char *)s);
	return (NULL);
}

static char	*ft_reads(int fd, char *stash)
{
	char	*buff;
	char	*tmp;
	ssize_t	by_r;

	if (!stash)
		stash = ft_strdup("");
	by_r = 1;
	buff = malloc (BUFFER_SIZE + 1);
	if (!buff)
		return (NULL);
	while (ft_strchr(stash, '\n') == NULL && by_r > 0)
	{
		by_r = read(fd, buff, BUFFER_SIZE);
		if (by_r < 0)
		{
			free(buff);
			return (NULL);
		}
		buff[by_r] = '\0';
		tmp = ft_strjoin(stash, buff);
		free(stash);
		stash = tmp;
	}
	free (buff);
	return (stash);
}

static char	*ft_upstash(char *stash)
{
	char	*p;
	char	*new_stash;
	size_t	start;
	size_t	len;

	if (!stash)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		return (NULL);
	}
	p = ft_strchr(stash, '\n');
	if (p == NULL)
	{
		free (stash);
		return (NULL);
	}
	start = (p - stash) + 1;
	len = ft_strlen (stash) - start;
	new_stash = ft_substr(stash, start, len);
	free(stash);
	return (new_stash);
}

static char	*ft_getline(char *stash)
{
	char	*p;
	char	*new_line;
	size_t	len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	if (stash[0] == '\n')
		return (ft_strdup("\n"));
	p = ft_strchr(stash, '\n');
	if (!p)
		len = ft_strlen(stash);
	else
		len = (p - stash) + 1;
	new_line = ft_substr(stash, 0, len);
	return (new_line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_reads(fd, stash);
	if (!stash)
		return (NULL);
	line = ft_getline(stash);
	stash = ft_upstash(stash);
	return (line);
}
