/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_dda.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:38:32 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:38:32 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Turns the hit distance into a vertical slice on the screen.
 * The ray direction is dir + plane * offset, so its length along the
 * view direction is always 1: the distance stored in r->dist is already
 * the perpendicular one and walls do not look bent (no fish-eye).
 * top/bottom are NOT clipped here; draw_column needs the real top to
 * know which part of the texture is visible when the wall is very close.
 */
static void	measure_wall(t_game *game, t_ray *r)
{
	if (r->dist < 0.0001)
		r->dist = 0.0001;
	r->slice_h = (int)(game->height / r->dist);
	r->top = game->height / 2 - r->slice_h / 2;
	r->bottom = r->top + r->slice_h;
}

/*
 * Walks the ray one grid line at a time (DDA).
 * At each step the closer of the next vertical / horizontal grid line is
 * crossed. The ray length at that crossing is saved in r->dist BEFORE
 * moving reach forward, so when a wall is found the distance is ready.
 * is_wall_at says "solid" outside the map, so the loop always ends.
 */
void	perform_dda(t_game *game)
{
	t_ray	*r;

	r = &game->ray;
	while (1)
	{
		if (r->reach_x < r->reach_y)
		{
			r->dist = r->reach_x;
			r->reach_x += r->cross_x;
			r->cell_x += r->step_x;
			r->side = SIDE_X;
		}
		else
		{
			r->dist = r->reach_y;
			r->reach_y += r->cross_y;
			r->cell_y += r->step_y;
			r->side = SIDE_Y;
		}
		if (is_wall_at(game, r->cell_x, r->cell_y))
			break ;
	}
	measure_wall(game, r);
}
