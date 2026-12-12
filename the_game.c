/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   the_game.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 12:00:00 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	else if (keycode == KEY_W)
		w_helper(game);
	else if (keycode == KEY_A)
		a_helper(game);
	else if (keycode == KEY_S)
		s_helper(game);
	else if (keycode == KEY_D)
		d_helper(game);
	else if (keycode == KEY_LEFT)
		left_helper(game);
	else if (keycode == KEY_RIGHT)
		right_helper(game);
	return (0);
}

static int	render_frame(t_game *game)
{
	put_texture(game);
	return (0);
}

void	the_game(t_game *game)
{
	mlx_hook(game->win, ON_KEYDOWN, KEYPRESS_MASK, key_press, game);
	mlx_hook(game->win, ON_DESTROY, 0, close_game, game);
	mlx_loop_hook(game->mlx, render_frame, game);
	mlx_loop(game->mlx);
}
