/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 21:31:25 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:42:38 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	drain_fd(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}

static void	fill_lines(int fd, t_game *game, char **lines)
{
	char	*line;
	int		i;

	i = 1;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (i >= MAX_LINES - 1)
		{
			free(line);
			drain_fd(fd);
			error_map(game, fd, lines, "map file is too long");
		}
		lines[i] = line;
		i++;
	}
	lines[i] = NULL;
}

char	**read_map(int fd, t_game *game)
{
	char	*first_line;
	char	**lines;

	first_line = get_next_line(fd);
	if (!first_line)
		error_map(game, fd, NULL, "map file is empty or unreadable");
	lines = (char **)ft_calloc(MAX_LINES, sizeof(char *));
	if (!lines)
	{
		free(first_line);
		drain_fd(fd);
		error_map(game, fd, NULL, "memory allocation failed");
	}
	lines[0] = first_line;
	fill_lines(fd, game, lines);
	return (lines);
}
