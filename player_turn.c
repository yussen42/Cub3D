/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_turn.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:40:21 by yussen            #+#    #+#             */
/*   Updated: 2026/11/18 20:40:21 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
