/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 21:31:25 by yussen            #+#    #+#             */
/*   Updated: 2026/08/08 21:31:25 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**alloc_lines(int fd, t_game *game, char *first_line)
{
	char	**lines;

	lines = (char **)malloc(4024 * sizeof(char *));
	if (!lines)
	{
		free(first_line);
		error_map(game, fd, NULL);
	}
	lines[0] = first_line;
	return (lines);
}

static void	fill_lines(int fd, t_game *game, char **lines)
{
	char	*line;
	int		i;

	i = 1;
	while (1)
	{
		if (i >= 4023)
			error_map(game, fd, lines);
		line = get_next_line(fd);
		if (!line)
			break ;
		lines[i] = line;
		i++;
	}
	lines[i] = NULL;
}

static char	**read_map_helper(int fd, t_game *game)
{
	char	*first_line;
	char	**lines;

	first_line = get_next_line(fd);
	if (!first_line)
		error_map(game, fd, NULL);
	lines = alloc_lines(fd, game, first_line);
	fill_lines(fd, game, lines);
	return (lines);
}

char	**read_map(int fd, t_game *game)
{
	char	**lines;

	lines = read_map_helper(fd, game);
	return (lines);
}