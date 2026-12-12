/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_query.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:38:19 by yussen            #+#    #+#             */
/*   Updated: 2026/11/18 20:38:19 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_wall_at(t_game *game, double x, double y)
{
	int	col;
	int	row;

	if (x < 0.0 || y < 0.0)
		return (1);
	col = (int)x;
	row = (int)y;
	if (row >= game->rows || !game->map[row])
		return (1);
	if (col >= (int)ft_strlen(game->map[row]))
		return (1);
	return (game->map[row][col] != '0');
}
