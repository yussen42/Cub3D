/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:40:42 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_dir(t_game *game, double dir_x, double dir_y)
{
	game->dir_x = dir_x;
	game->dir_y = dir_y;
	game->plane_x = -dir_y * FOV_PLANE;
	game->plane_y = dir_x * FOV_PLANE;
}

void	init_player(t_game *game)
{
	game->cam_x = game->player_x + 0.5;
	game->cam_y = game->player_y + 0.5;
	if (game->player_dir == 'N')
		set_dir(game, 0, -1);
	else if (game->player_dir == 'S')
		set_dir(game, 0, 1);
	else if (game->player_dir == 'E')
		set_dir(game, 1, 0);
	else if (game->player_dir == 'W')
		set_dir(game, -1, 0);
	game->map[game->player_y][game->player_x] = '0';
}
