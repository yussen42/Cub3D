/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 21:28:13 by yussen            #+#    #+#             */
/*   Updated: 2026/08/08 21:28:13 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (0);
	while (line[i])
	{
		if ((line[i] == ' ') || (line[i] >= 9 && line[i] <= 13))
			i++;
		else
			return (0);
	}
	return (1);
}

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
	{
		if (game->floor_rgb[0] != -1)
			exit_error(game);
		if (!parse_color_line(line, game->floor_rgb))
			exit_error(game);
	}
	else if (id == ID_C)
	{
		if (game->ceil_rgb[0] != -1)
			exit_error(game);
		if (!parse_color_line(line, game->ceil_rgb))
			exit_error(game);
	}
}

static void	copy_map_lines(t_game *game, char **lines, int start_index)
{
	int	i;
	int	len;

	game->rows = 0;
	while (lines[start_index + game->rows])
		game->rows++;
	game->map = (char **)malloc((game->rows + 1) * sizeof(char *));
	if (!game->map)
		exit_error(game);
	i = 0;
	game->cols = 0;
	while (i < game->rows)
	{
		game->map[i] = ft_strdup(lines[start_index + i]);
		if (!game->map[i])
			exit_error(game);
		len = ft_strlen(game->map[i]);
		while (len > 0 && (game->map[i][len - 1] == '\n'
				|| game->map[i][len - 1] == '\r'))
			game->map[i][--len] = '\0';
		if (len > game->cols)
			game->cols = len;
		i++;
	}
	game->map[i] = NULL;
}

int	parse_map(t_game *game, char **lines)
{
	int	i;
	int	id;

	i = 0;
	while (lines[i])
	{
		if (!is_empty_line(lines[i]))
		{
			id = get_id(lines[i]);
			if (id == -1)
				break ;
			send_id(game, lines[i], id);
		}
		i++;
	}
	if (!lines[i])
		exit_error(game);
	copy_map_lines(game, lines, i);
	if (!game->no_path || !game->so_path || !game->we_path || !game->ea_path)
		exit_error(game);
	return (1);
}
