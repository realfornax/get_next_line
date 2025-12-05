/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oelfarsa <oelfarsa@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 18:09:19 by oelfarsa          #+#    #+#             */
/*   Updated: 2025/12/03 17:29:55 by oelfarsa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_line(int fd, char *save)
{
	char	*buffer;
	char	*tmp;
	int		read_n;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!ft_strchr(save, '\n'))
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
	static char	*save[1024];
	char		*line;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	save[fd] = read_line(fd, save[fd]);
	if (!save[fd])
		return (NULL);
	line = cut_line(save[fd]);
	save[fd] = clean_save(save[fd]);
	return (line);
}
