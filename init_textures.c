/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/04 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:40:47 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	*load_one_texture(t_game *game, char *path, int *width,
	int *height)
{
	void	*img;

	img = mlx_xpm_file_to_image(game->mlx, path, width, height);
	if (!img)
		exit_error(game, "could not load texture (missing or invalid .xpm)");
	return (img);
}

void	init_textures(t_game *game)
{
	game->t_no = load_one_texture(game, game->no_path,
			&game->no_width, &game->no_height);
	game->t_so = load_one_texture(game, game->so_path,
			&game->so_width, &game->so_height);
	game->t_we = load_one_texture(game, game->we_path,
			&game->we_width, &game->we_height);
	game->t_ea = load_one_texture(game, game->ea_path,
			&game->ea_width, &game->ea_height);
}
