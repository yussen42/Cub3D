/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:41:07 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:57:55 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Moves the player by (sx, sy) only if the new position is a floor cell.
 * is_wall_at treats walls, spaces and everything outside the map as
 * solid, so the player can never leave the map or stand inside a wall.
 * If the target is solid the key press is simply ignored.
 */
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

/* forward: along the view direction */
void	w_helper(t_game *game)
{
	walk(game, game->dir_x * MOVE_SPEED, game->dir_y * MOVE_SPEED);
}

/* backward: against the view direction */
void	s_helper(t_game *game)
{
	walk(game, -game->dir_x * MOVE_SPEED, -game->dir_y * MOVE_SPEED);
}

/*
 * Strafing uses the direction turned by 90 degrees.
 * Right of (x, y) is (-y, x) because the map y axis points down;
 * left is the opposite, (y, -x).
 */
void	a_helper(t_game *game)
{
	walk(game, game->dir_y * MOVE_SPEED, -game->dir_x * MOVE_SPEED);
}

void	d_helper(t_game *game)
{
	walk(game, -game->dir_y * MOVE_SPEED, game->dir_x * MOVE_SPEED);
}
