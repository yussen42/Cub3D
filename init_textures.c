/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/04 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/09/04 12:00:00 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	load_one_texture(t_game *game, char *path, void **img,
	int *width, int *height)
{
	*img = mlx_xpm_file_to_image(game->mlx, path, width, height);
	if (!*img)
		exit_error(game);
}

void	init_textures(t_game *game)
{
	load_one_texture(game, game->no_path, &game->t_no,
		&game->no_width, &game->no_height);
	load_one_texture(game, game->so_path, &game->t_so,
		&game->so_width, &game->so_height);
	load_one_texture(game, game->we_path, &game->t_we,
		&game->we_width, &game->we_height);
	load_one_texture(game, game->ea_path, &game->t_ea,
		&game->ea_width, &game->ea_height);
}
