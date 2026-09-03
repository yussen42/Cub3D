/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 18:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/09/03 18:00:00 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**init_map(t_game *game)
{
	char	**map_temp;
	int		i;

	i = 0;
	map_temp = (char **)malloc((game->rows + 1) * sizeof(char *));
	if (!map_temp)
		exit_error(game);
	while (i < game->rows)
	{
		map_temp[i] = ft_strdup(game->map[i]);
		if (!map_temp[i])
			exit_error(game);
		i++;
	}
	map_temp[i] = NULL;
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

int	flood_fill(t_game *game)
{
	char	**map;
	int		leaked;

	map = init_map(game);
	leaked = fill(map, game->player_x, game->player_y, game);
	free_map(map);
	if (leaked)
		exit_error(game);
	return (1);
}
