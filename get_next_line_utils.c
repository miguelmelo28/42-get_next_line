/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: mmelo <mmelo@student.codam.nl>               +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/19 10:20:25 by mmelo         #+#    #+#                 */
/*   Updated: 2026/03/23 21:02:18 by mmelo         ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char const *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	c = c % 256;
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == c)
			return ((char *)s);
		s++;
	}
	if (*s == c)
		return ((char *)s);
	return (0);
}

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char	*src_;
	unsigned char	*dest_;

	src_ = (unsigned char *)src;
	dest_ = (unsigned char *)dest;
	if (src > dest)
		while (n--)
			*dest_++ = *src_++;
	else if (src < dest)
		while (n--)
			dest_[n] = src_[n];
	return (dest);
}

char	*ft_strjoin_alt(char *s1, char *s2, size_t count)
{
	char	*str;
	size_t	len_s1;
	size_t	len_s2;

	if (!s1)
		s1 = ft_strdup("");
	if (!s1 || !s2)
		return (0);
	len_s1 = ft_strlen(s1);
	len_s2 = count;
	str = malloc(len_s1 + len_s2 + 1);
	if (str == 0)
		return (0);
	ft_memmove(str, s1, len_s1);
	ft_memmove(str + len_s1, s2, len_s2);
	str[len_s1 + len_s2] = '\0';
	free(s1);
	return (str);
}

char	*ft_strdup(const char *s)
{
	char	*duplicate;
	size_t	size;

	size = ft_strlen(s) + 1;
	duplicate = malloc(size);
	if (duplicate == 0)
		return (0);
	ft_memmove(duplicate, s, size);
	return (duplicate);
}
