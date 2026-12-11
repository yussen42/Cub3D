/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 21:28:13 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:41:14 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	get_id(char *line)
{
	if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "NO\t", 3) == 0)
		return (ID_NO);
	if (ft_strncmp(line, "SO ", 3) == 0 || ft_strncmp(line, "SO\t", 3) == 0)
		return (ID_SO);
	if (ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "WE\t", 3) == 0)
		return (ID_WE);
	if (ft_strncmp(line, "EA ", 3) == 0 || ft_strncmp(line, "EA\t", 3) == 0)
		return (ID_EA);
	if (ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "F\t", 2) == 0)
		return (ID_F);
	if (ft_strncmp(line, "C ", 2) == 0 || ft_strncmp(line, "C\t", 2) == 0)
		return (ID_C);
	return (-1);
}

static void	set_color(t_game *game, char *line, int rgb[3])
{
	if (rgb[0] != -1)
		exit_error(game, "duplicate color identifier (F or C)");
	if (!parse_color_line(line, rgb))
		exit_error(game, "invalid color, expected R,G,B with values 0-255");
}

static void	send_id(t_game *game, char *line, int id)
{
	if (id == ID_NO)
		parse_no(game, line);
	else if (id == ID_SO)
		parse_so(game, line);
	else if (id == ID_WE)
		parse_we(game, line);
	else if (id == ID_EA)
		parse_ea(game, line);
	else if (id == ID_F)
		set_color(game, line, game->floor_rgb);
	else if (id == ID_C)
		set_color(game, line, game->ceil_rgb);
}

static void	copy_map_lines(t_game *game, char **lines, int start_index)
{
	int	i;
	int	len;

	game->rows = count_map_rows(game, lines, start_index);
	game->map = (char **)ft_calloc(game->rows + 1, sizeof(char *));
	if (!game->map)
		exit_error(game, "memory allocation failed");
	i = 0;
	game->cols = 0;
	while (i < game->rows)
	{
		game->map[i] = ft_strdup(lines[start_index + i]);
		if (!game->map[i])
			exit_error(game, "memory allocation failed");
		len = ft_strlen(game->map[i]);
		while (len > 0 && (game->map[i][len - 1] == '\n'
				|| game->map[i][len - 1] == '\r'))
			game->map[i][--len] = '\0';
		if (len > game->cols)
			game->cols = len;
		i++;
	}
}

int	parse_map(t_game *game, char **lines)
{
	int		i;
	int		id;
	char	*trimmed;

	i = 0;
	while (lines[i])
	{
		if (!is_empty_line(lines[i]))
		{
			trimmed = skip_spaces(lines[i]);
			id = get_id(trimmed);
			if (id == -1)
				break ;
			send_id(game, trimmed, id);
		}
		i++;
	}
	if (!game->no_path || !game->so_path || !game->we_path || !game->ea_path)
		exit_error(game, "missing texture identifier (NO, SO, WE or EA)");
	check_missing_colors(game);
	if (!lines[i])
		exit_error(game, "map is missing");
	copy_map_lines(game, lines, i);
	return (1);
}
