/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:41:07 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:41:07 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Moves the player by (sx, sy) unless that would push it into a wall.
 * The player is a square of half-size PLAYER_RADIUS, not a point, so
 * the camera never gets so close that a wall fills the whole screen.
 * Each axis is tested on its own: only the two corners on the side we
 * move towards (the leading edge) can enter a new cell. If x is blocked
 * but y is free the player still slides along the wall.
 */
static void	walk(t_game *game, double sx, double sy)
{
	double	edge;

	if (sx > 0)
		edge = game->cam_x + sx + PLAYER_RADIUS;
	else
		edge = game->cam_x + sx - PLAYER_RADIUS;
	if (!is_wall_at(game, edge, game->cam_y - PLAYER_RADIUS)
		&& !is_wall_at(game, edge, game->cam_y + PLAYER_RADIUS))
		game->cam_x += sx;
	if (sy > 0)
		edge = game->cam_y + sy + PLAYER_RADIUS;
	else
		edge = game->cam_y + sy - PLAYER_RADIUS;
	if (!is_wall_at(game, game->cam_x - PLAYER_RADIUS, edge)
		&& !is_wall_at(game, game->cam_x + PLAYER_RADIUS, edge))
		game->cam_y += sy;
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
