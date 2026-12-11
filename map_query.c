/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_query.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:38:19 by eratasoy          #+#    #+#             */
/*   Updated: 2026/11/18 20:38:19 by eratasoy         ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
 * Answers "can nothing pass through the point (x, y)?".
 * Map rows have different lengths and may contain spaces (void), so
 * anything that is not a known floor cell '0' is treated as solid:
 * negative coordinates, rows past the end, columns past the row end,
 * walls '1' and spaces ' '. This keeps both rays and the player inside.
 * The negative check comes first because (int)-0.5 would round to 0.
 */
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
