/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy@student.42istanbul.com.tr         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:39:04 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:39:04 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_tex(t_ray *r, void *img, int w, int h)
{
	int	endian;

	r->tex = img;
	r->tex_w = w;
	r->tex_h = h;
	r->tex_addr = mlx_get_data_addr(img, &r->tex_bpp, &r->tex_line, &endian);
}

static void	pick_texture(t_game *game, t_ray *r)
{
	if (r->side == SIDE_Y && r->dy < 0)
		set_tex(r, game->t_no, game->no_width, game->no_height);
	else if (r->side == SIDE_Y)
		set_tex(r, game->t_so, game->so_width, game->so_height);
	else if (r->dx > 0)
		set_tex(r, game->t_ea, game->ea_width, game->ea_height);
	else
		set_tex(r, game->t_we, game->we_width, game->we_height);
}

int	choose_texture_x(t_game *game)
{
	t_ray	*r;
	double	hit;
	int		tex_x;

	r = &game->ray;
	if (r->side == SIDE_X)
		hit = game->cam_y + r->dist * r->dy;
	else
		hit = game->cam_x + r->dist * r->dx;
	hit -= floor(hit);
	tex_x = (int)(hit * r->tex_w);
	if ((r->side == SIDE_X && r->dx < 0) || (r->side == SIDE_Y && r->dy > 0))
		tex_x = r->tex_w - 1 - tex_x;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= r->tex_w)
		tex_x = r->tex_w - 1;
	return (tex_x);
}

static unsigned int	texel(t_ray *r, int tex_x, int depth)
{
	long	tex_y;
	char	*src;

	tex_y = (long)depth * r->tex_h / r->slice_h;
	if (tex_y >= r->tex_h)
		tex_y = r->tex_h - 1;
	src = r->tex_addr + tex_y * r->tex_line + tex_x * (r->tex_bpp / 8);
	return (*(unsigned int *)src);
}

void	draw_column(t_game *game, int screen_x)
{
	t_ray	*r;
	int		tex_x;
	int		y;
	int		end;

	r = &game->ray;
	pick_texture(game, r);
	tex_x = choose_texture_x(game);
	y = r->top;
	if (y < 0)
		y = 0;
	end = r->bottom;
	if (end > game->height)
		end = game->height;
	while (y < end)
	{
		put_pixel(game, screen_x, y, (int)texel(r, tex_x, y - r->top));
		y++;
	}
}
