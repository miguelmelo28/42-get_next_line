/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: mmelo <mmelo@student.codam.nl>               +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/19 10:16:16 by mmelo         #+#    #+#                 */
/*   Updated: 2026/03/26 14:20:03 by mmelo         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 30
#endif

static char	*extract(char *rest)
{
	char	*new;
	char	*nl;

	nl = ft_strchr(rest, '\n');
	if (nl && *(nl + 1))
		new = ft_strdup(nl + 1);
	else
		new = 0;
	free(rest);
	return (new);
}

static char	*return_string(char *rest)
{
	char	*new;
	size_t	i;

	i = 0;
	if (!*rest)
		return (0);
	if (!ft_strchr(rest, '\n'))
		new = ft_strdup(rest);
	else
	{
		while (rest[i] != '\n')
			++i;
		new = malloc(i + 2);
		if (!new)
			return (0);
		ft_memmove(new, rest, i + 1);
		new[i + 1] = '\0';
	}
	return (new);
}

static char *read_line(char *rest, int fd)
{
	char	*buf;
	int		count;

	buf = malloc(BUFFER_SIZE);
	if (!buf)
		return (0);
	count = 1;
	while (count > 0 && !ft_strchr(rest, '\n'))
	{
		count = read(fd, buf, BUFFER_SIZE);
		if (count < 0)
		{
			free(rest);
			free(buf);
			return (0);
		}
		rest = ft_strjoin_alt(rest, buf, count);
	}
	free(buf);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*str;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (0);
	rest = read_line(rest, fd);
	if (!rest)
		return (0);
	str = return_string(rest);
	rest = extract(rest);
	return (str);
}
