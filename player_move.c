/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:41:07 by yussen            #+#    #+#             */
/*   Updated: 2026/11/18 20:57:55 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	walk(t_game *game, double sx, double sy)
{
	double	next_x;
	double	next_y;

	next_x = game->cam_x + sx;
	next_y = game->cam_y + sy;
	if (is_wall_at(game, next_x, next_y))
		return ;
	game->cam_x = next_x;
	game->cam_y = next_y;
}

void	w_helper(t_game *game)
{
	walk(game, game->dir_x * MOVE_SPEED, game->dir_y * MOVE_SPEED);
}

void	s_helper(t_game *game)
{
	walk(game, -game->dir_x * MOVE_SPEED, -game->dir_y * MOVE_SPEED);
}

void	a_helper(t_game *game)
{
	walk(game, game->dir_y * MOVE_SPEED, -game->dir_x * MOVE_SPEED);
}

void	d_helper(t_game *game)
{
	walk(game, -game->dir_y * MOVE_SPEED, game->dir_x * MOVE_SPEED);
}
