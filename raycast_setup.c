/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_setup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:37:55 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:37:55 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static double	cell_crossing(double component)
{
	if (component == 0.0)
		return (1e30);
	return (fabs(1.0 / component));
}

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
