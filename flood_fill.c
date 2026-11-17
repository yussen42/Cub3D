/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 18:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:40:22 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**init_map(t_game *game)
{
	char	**map_temp;
	int		i;

	map_temp = (char **)ft_calloc(game->rows + 1, sizeof(char *));
	if (!map_temp)
		exit_error(game, "memory allocation failed");
	i = 0;
	while (i < game->rows)
	{
		map_temp[i] = ft_strdup(game->map[i]);
		if (!map_temp[i])
		{
			free_map(map_temp);
			exit_error(game, "memory allocation failed");
		}
		i++;
	}
	return (map_temp);
}

static int	fill(char **map, int x, int y, t_game *game)
{
	int	len;

	if (y < 0 || y >= game->rows)
		return (1);
	if (x < 0)
		return (1);
	len = ft_strlen(map[y]);
	if (x >= len)
		return (1);
	if (map[y][x] == ' ')
		return (1);
	if (map[y][x] == '1' || map[y][x] == 'V')
		return (0);
	map[y][x] = 'V';
	if (fill(map, x + 1, y, game))
		return (1);
	if (fill(map, x - 1, y, game))
		return (1);
	if (fill(map, x, y + 1, game))
		return (1);
	return (fill(map, x, y - 1, game));
}

static int	is_walkable(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	check_other_regions(char **map, t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (is_walkable(map[y][x]) && fill(map, x, y, game))
				return (1);
			x++;
		}
		y++;
	}
	return (0);
}

int	flood_fill(t_game *game)
{
	char	**map;
	int		leaked;

	map = init_map(game);
	leaked = fill(map, game->player_x, game->player_y, game);
	if (!leaked)
		leaked = check_other_regions(map, game);
	free_map(map);
	if (leaked)
		exit_error(game, "map is not closed/surrounded by walls");
	return (1);
}
