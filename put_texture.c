/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_texture.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 12:00:00 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(t_game *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= game->width || y >= game->height)
		return ;
	dst = game->frame_addr + (y * game->frame_line_len
			+ x * (game->frame_bpp / 8));
	*(unsigned int *)dst = color;
}

static void	draw_background(t_game *game)
{
	int	x;
	int	y;
	int	color;

	y = 0;
	while (y < game->height)
	{
		if (y < game->height / 2)
			color = game->ceil_color;
		else
			color = game->floor_color;
		x = 0;
		while (x < game->width)
		{
			put_pixel(game, x, y, color);
			x++;
		}
		y++;
	}
}

/*
 * Her frame'de mlx_loop_hook tarafindan cagrilir:
 * 1) tavan / zemin renkleri frame buffer'a boyanir  [yussen]
 * 2) her ekran sutunu icin ray atilir ve duvar cizilir [eratasoy]
 * 3) hazir frame tek seferde pencereye basilir        [yussen]
 */
void	put_texture(t_game *game)
{
	int	x;

	draw_background(game);
	x = 0;
	while (x < game->width)
	{
		compute_ray(game, x);
		perform_dda(game);
		draw_column(game, x);
		x++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->frame_img, 0, 0);
}
