/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_diff_c.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 20:12:09 by yussen            #+#    #+#             */
/*   Updated: 2026/08/09 20:12:09 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	check_line_chars(t_game *game, char *line, int row, int *count)
{
	int	j;

	j = 0;
	while (line[j])
	{
		if (line[j] != '1' && line[j] != '0' && line[j] != ' '
			&& line[j] != 'N' && line[j] != 'S' && line[j] != 'E'
			&& line[j] != 'W')
			exit_error(game, "invalid character in map");
		if (line[j] == 'N' || line[j] == 'S'
			|| line[j] == 'E' || line[j] == 'W')
		{
			(*count)++;
			game->player_x = j;
			game->player_y = row;
			game->player_dir = line[j];
		}
		j++;
	}
}

int	check_diff_c(t_game *game)
{
	int	i;
	int	spawn_count;

	i = 0;
	spawn_count = 0;
	while (game->map[i])
	{
		check_line_chars(game, game->map[i], i, &spawn_count);
		i++;
	}
	if (spawn_count == 0)
		exit_error(game, "map has no player start position (N, S, E or W)");
	if (spawn_count > 1)
		exit_error(game, "map has more than one player start position");
	return (0);
}
