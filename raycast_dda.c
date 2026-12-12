/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_dda.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:38:32 by yussen            #+#    #+#             */
/*   Updated: 2026/11/18 20:38:32 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	measure_wall(t_game *game, t_ray *r)
{
	if (r->dist < 0.0001)
		r->dist = 0.0001;
	r->slice_h = (int)(game->height / r->dist);
	r->top = game->height / 2 - r->slice_h / 2;
	r->bottom = r->top + r->slice_h;
}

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
