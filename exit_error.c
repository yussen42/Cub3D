/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_error.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:57:06 by yussen            #+#    #+#             */
/*   Updated: 2026/11/18 20:22:24 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	free_paths(t_game *game)
{
	free(game->no_path);
	free(game->so_path);
	free(game->we_path);
	free(game->ea_path);
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_map(game->lines);
	free_map(game->map);
	free_paths(game);
	if (game->mlx)
	{
		free_img(game);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free(game);
}

void	exit_error(t_game *game, char *msg)
{
	ft_putstr_fd("Error: ", 2);
	if (msg)
	{
		ft_putstr_fd(msg, 2);
		ft_putstr_fd("\n", 2);
	}
	free_game(game);
	exit(1);
}

int	close_game(t_game *game)
{
	free_game(game);
	exit(0);
	return (0);
}
