/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelfarsa <oelfarsa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 19:29:42 by oelfarsa          #+#    #+#             */
/*   Updated: 2025/12/02 11:44:32 by oelfarsa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_line(int fd, char *save)
{
	char	*buffer;
	char	*tmp;
	int		read_n;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!save || !ft_strchr(save, '\n'))
	{
		read_n = read(fd, buffer, BUFFER_SIZE);
		if (read_n == 0)
			break ;
		if (read_n == -1)
			return (free(buffer), free(save), NULL);
		buffer[read_n] = '\0';
		tmp = save;
		save = ft_strjoin(save, buffer);
		free(tmp);
	}
	free (buffer);
	return (save);
}

static char	*cut_line(char *save)
{
	char	*line;
	size_t	i;
	size_t	l;

	if (!save || !save[0])
		return (NULL);
	l = ft_linelen(save);
	line = malloc(l + 2);
	if (!line)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
	{
		line[i] = save[i];
		i++;
	}
	if (save[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*clean_save(char *save)
{
	char	*left;
	size_t	save_len;
	size_t	i;
	size_t	j;

	i = ft_linelen(save);
	if (!save[i])
		return (free(save), NULL);
	save_len = ft_strlen(save);
	left = malloc(save_len - i + 1);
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

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = read_line(fd, save);
	if (!save)
		return (NULL);
	line = cut_line(save);
	save = clean_save(save);
	return (line);
}
