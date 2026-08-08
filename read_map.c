/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 03:10:27 by yussen            #+#    #+#             */
/*   Updated: 2026/08/08 03:10:27 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**alloc_map(int fd, t_game *game, char *first_line)
{
	char	**map;

	map = (char **)malloc(4024 * sizeof(char *));
	if (!map)
	{
		free(first_line);
		error_map(game, fd, NULL);
	}
	map[0] = first_line;
	return (map);
}

static void	fill_map(int fd, t_game *game, char **map)
{
	char	*map_line;
	int		i;

	i = 1;
	while (1)
	{
		if (i >= 4023)
			error_map(game, fd, map);
		map_line = get_next_line(fd);
		if (!map_line)
			break ;
		map[i] = map_line;
		i++;
	}
	map[i] = NULL;
}

static char	**read_map_helper(int fd, t_game *game)
{
	char	*first_line;
	char	**map;

	first_line = get_next_line(fd);
	if (!first_line)
		error_map(game, fd, NULL);
	map = alloc_map(fd, game, first_line);
	fill_map(fd, game, map);
	return (map);
}

char	**read_map(int fd, t_game *game)
{
	char	**map;

	map = read_map_helper(fd, game);
	return (map);
}