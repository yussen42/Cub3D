/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/04 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:40:35 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		exit_error(game, "mlx_init failed (no display available?)");
	game->win = mlx_new_window(game->mlx, game->width, game->height, "cub3D");
	if (!game->win)
		exit_error(game, "could not create window");
}

static void	init_frame(t_game *game)
{
	game->frame_img = mlx_new_image(game->mlx, game->width, game->height);
	if (!game->frame_img)
		exit_error(game, "could not create frame image");
	game->frame_addr = mlx_get_data_addr(game->frame_img, &game->frame_bpp,
			&game->frame_line_len, &game->frame_endian);
	if (!game->frame_addr)
		exit_error(game, "could not get frame image address");
}

static void	init_colors(t_game *game)
{
	game->floor_color = (game->floor_rgb[0] << 16)
		| (game->floor_rgb[1] << 8) | game->floor_rgb[2];
	game->ceil_color = (game->ceil_rgb[0] << 16)
		| (game->ceil_rgb[1] << 8) | game->ceil_rgb[2];
}

void	init_game(t_game *game)
{
	game->width = WIN_WIDTH;
	game->height = WIN_HEIGHT;
	init_player(game);
	init_window(game);
	init_frame(game);
	init_colors(game);
	init_textures(game);
}
