/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelfarsa <oelfarsa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 19:29:42 by oelfarsa          #+#    #+#             */
/*   Updated: 2025/11/30 11:28:46 by oelfarsa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_line(int fd, char *save)
{
	char	*buffer;
	char	*tmp;
	int		r;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!save || !ft_strchr(save, '\n'))
	{
		r = read(fd, buffer, BUFFER_SIZE);
		if (r == 0)
			break ;
		if (r == -1)
			return (free(buffer), free(save), NULL);
		buffer[r] = '\0';
		tmp = save;
		save = ft_strjoin(save, buffer);
		free(tmp);
	}
	free (buffer);
	return (save);
}

static char	*cut_line(char *save)
{
	char	*alloc;
	size_t	i;
	size_t	l;

	if (!save || !save[0])
		return (NULL);
	l = 0;
	while (save[l] && save[l] != '\n')
		l++;
	alloc = malloc(l + 2);
	if (!alloc)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
	{
		alloc[i] = save[i];
		i++;
	}
	if (save[i] == '\n')
	{
		alloc[i] = '\n';
		i++;
	}
	alloc[i] = '\0';
	return (alloc);
}

static char	*clean_save(char *save)
{
	char	*left;
	size_t	i;
	size_t	j;

	i = 0;
	while (save[i] && save[i] != '\n')
		i++;
	if (!save[i])
		return (free(save), NULL);
	left = malloc(ft_strlen(save) - i + 1);
	if (!left)
		return (NULL);
	i++;
	j = 0;
	while (save[i])
		left[j++] = save[i++];
	left[j] = '\0';
	if (left[0] == '\0')
		return (free(left), free(save), NULL);
	free(save);
	return (left);
}

char	*get_next_line(int fd)
{
	static char	*save;
	char		*line;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	save = read_line(fd, save);
	if (!save)
		return (NULL);
	line = cut_line(save);
	save = clean_save(save);
	return (line);
}
