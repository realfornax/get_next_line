/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelfarsa <oelfarsa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 18:10:24 by oelfarsa          #+#    #+#             */
/*   Updated: 2025/12/02 13:22:04 by oelfarsa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

size_t	ft_linelen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	return (i);
}

int	ft_strchr(const char *str, int c)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strdup(const char *str)
{
	size_t	i;
	size_t	l;
	char	*alloc;

	if (!str)
		return (NULL);
	l = ft_strlen(str);
	alloc = malloc(sizeof(char) * l + 1);
	if (!alloc)
		return (NULL);
	i = 0;
	while (str[i])
	{
		alloc[i] = str[i];
		i++;
	}
	alloc[i] = '\0';
	return (alloc);
}

char	*ft_strjoin(const char *str1, const char *str2)
{
	size_t	l;
	char	*start;
	char	*alloc;

	if (!str1 && !str2)
		return (NULL);
	if (!str1)
		return (ft_strdup(str2));
	if (!str2)
		return (ft_strdup(str1));
	l = ft_strlen(str1) + ft_strlen(str2);
	alloc = malloc(sizeof(char) * l + 1);
	if (!alloc)
		return (NULL);
	start = alloc;
	while (*str1)
		*alloc++ = *str1++;
	while (*str2)
		*alloc++ = *str2++;
	*alloc = '\0';
	return (start);
}
