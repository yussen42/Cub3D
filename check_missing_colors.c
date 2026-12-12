/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_missing_colors.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 19:29:20 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:39:11 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	check_missing_colors(t_game *game)
{
	if (game->floor_rgb[0] == -1)
		exit_error(game, "missing floor color (F)");
	if (game->ceil_rgb[0] == -1)
		exit_error(game, "missing ceiling color (C)");
}
