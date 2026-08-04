/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 10:54:48 by yussen            #+#    #+#             */
/*   Updated: 2025/08/09 06:10:47 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static	void	ft_and_juctice_for_all(char *s1, char *s2)
{
	free(s1);
	free(s2);
}

static	char	*ft_next_line(char *buff)
{
	char	*temp;
	char	*newline;
	int		j;

	j = 0;
	newline = ft_strchr(buff, '\n');
	if (!newline)
	{
		free(buff);
		return (NULL);
	}
	temp = malloc(ft_strlen(newline + 1) + 1);
	if (!temp)
	{
		free(buff);
		return (NULL);
	}
	while (newline[j + 1])
	{
		temp[j] = newline[j + 1];
		j++;
	}
	temp[j] = '\0';
	free(buff);
	return (temp);
}

static char	*ft_line_edit(char *buff)
{
	int		i;
	int		j;
	char	*ptr;

	i = 0;
	while (buff[i])
	{
		if (buff[i] == '\n')
			break ;
		i++;
	}
	j = 0;
	ptr = malloc(i + 2);
	if (!ptr)
		return (NULL);
	while (j != i + 1)
	{
		ptr[j] = buff[j];
		j++;
	}
	ptr[j] = '\0';
	return (ptr);
}

static char	*ft_read(int fd, char *buff)
{
	char	*buffer;
	ssize_t	bytes_read;
	char	*old_buff;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!ft_strchr(buff, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0 || (!bytes_read && !*buff))
		{
			ft_and_juctice_for_all(buffer, buff);
			return (NULL);
		}
		if (!bytes_read)
			break ;
		buffer[bytes_read] = '\0';
		old_buff = buff;
		buff = ft_strjoin(buff, buffer);
		free(old_buff);
		if (!buff)
			return (free(buffer), NULL);
	}
	return (free(buffer), buff);
}

char	*get_next_line(int fd)
{
	static char	*buff;
	char		*line;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	if (!buff)
		buff = ft_calloc(BUFFER_SIZE + 1, 1);
	if (!buff)
		return (NULL);
	buff = ft_read(fd, buff);
	if (!buff || !*buff)
	{
		free(buff);
		buff = NULL;
		return (NULL);
	}
	line = ft_line_edit(buff);
	if (!line)
	{
		free(buff);
		buff = NULL;
		return (NULL);
	}
	buff = ft_next_line(buff);
	return (line);
}
