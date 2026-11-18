/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_setup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:37:55 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:37:55 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Length of ray needed to move exactly one cell along an axis.
 * A ray parallel to the axis (component == 0) never crosses it,
 * so a huge value is returned instead of dividing by zero.
 */
static double	cell_crossing(double component)
{
	if (component == 0.0)
		return (1e30);
	return (fabs(1.0 / component));
}

/*
 * Chooses left/right walking direction and the ray length from the
 * camera to the first vertical grid line in that direction.
 */
static void	aim_x(t_game *game, t_ray *r)
{
	if (r->dx < 0)
	{
		r->step_x = -1;
		r->reach_x = (game->cam_x - r->cell_x) * r->cross_x;
	}
	else
	{
		r->step_x = 1;
		r->reach_x = (r->cell_x + 1.0 - game->cam_x) * r->cross_x;
	}
}

/* Same idea as aim_x, for up/down and horizontal grid lines. */
static void	aim_y(t_game *game, t_ray *r)
{
	if (r->dy < 0)
	{
		r->step_y = -1;
		r->reach_y = (game->cam_y - r->cell_y) * r->cross_y;
	}
	else
	{
		r->step_y = 1;
		r->reach_y = (r->cell_y + 1.0 - game->cam_y) * r->cross_y;
	}
}

/*
 * Builds the ray that goes through column screen_x.
 * offset runs from -1 (left edge) to +1 (right edge); the ray direction
 * is the view direction pushed sideways along the camera plane by offset.
 */
void	compute_ray(t_game *game, int screen_x)
{
	t_ray	*r;
	double	offset;

	r = &game->ray;
	offset = 2.0 * screen_x / (double)game->width - 1.0;
	r->dx = game->dir_x + game->plane_x * offset;
	r->dy = game->dir_y + game->plane_y * offset;
	r->cell_x = (int)game->cam_x;
	r->cell_y = (int)game->cam_y;
	r->cross_x = cell_crossing(r->dx);
	r->cross_y = cell_crossing(r->dy);
	aim_x(game, r);
	aim_y(game, r);
}
