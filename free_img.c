/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_img.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/04 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:40:29 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_img(t_game *game)
{
	if (game->frame_img)
		mlx_destroy_image(game->mlx, game->frame_img);
	if (game->t_no)
		mlx_destroy_image(game->mlx, game->t_no);
	if (game->t_so)
		mlx_destroy_image(game->mlx, game->t_so);
	if (game->t_we)
		mlx_destroy_image(game->mlx, game->t_we);
	if (game->t_ea)
		mlx_destroy_image(game->mlx, game->t_ea);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
}
