/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_turn.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:40:21 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:40:21 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Rotates the view by `angle` radians with the 2D rotation matrix
 *   | cos -sin |
 *   | sin  cos |
 * Both the view direction and the camera plane are rotated, so the
 * plane stays perpendicular to the direction and the FOV is unchanged.
 * The map y axis points down, so a positive angle turns to the right.
 */
static void	turn(t_game *game, double angle)
{
	double	c;
	double	s;
	double	old;

	c = cos(angle);
	s = sin(angle);
	old = game->dir_x;
	game->dir_x = old * c - game->dir_y * s;
	game->dir_y = old * s + game->dir_y * c;
	old = game->plane_x;
	game->plane_x = old * c - game->plane_y * s;
	game->plane_y = old * s + game->plane_y * c;
}

void	left_helper(t_game *game)
{
	turn(game, -ROT_SPEED);
}

void	right_helper(t_game *game)
{
	turn(game, ROT_SPEED);
}
