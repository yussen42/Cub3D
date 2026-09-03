/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_dir_tex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 18:21:45 by yussen            #+#    #+#             */
/*   Updated: 2026/09/01 18:21:45 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*extract_path(char *line, size_t skip)
{
	size_t	start;
	size_t	end;
	size_t	len;

	start = skip;
	while (line[start] == ' ' || line[start] == '\t')
		start++;
	end = ft_strlen(line);
	if (end > 0 && line[end - 1] == '\n')
		end--;
	if (end > 0 && line[end - 1] == '\r')
		end--;
	if (end < start)
		len = 0;
	else
		len = end - start;
	return (ft_substr(line, start, len));
}

int	parse_no(t_game *game, char *line)
{
	if (game->no_path)
		exit_error(game);
	game->no_path = extract_path(line, 3);
	if (!game->no_path)
		exit_error(game);
	return (1);
}

int	parse_so(t_game *game, char *line)
{
	if (game->so_path)
		exit_error(game);
	game->so_path = extract_path(line, 3);
	if (!game->so_path)
		exit_error(game);
	return (1);
}

int	parse_we(t_game *game, char *line)
{
	if (game->we_path)
		exit_error(game);
	game->we_path = extract_path(line, 3);
	if (!game->we_path)
		exit_error(game);
	return (1);
}

int	parse_ea(t_game *game, char *line)
{
	if (game->ea_path)
		exit_error(game);
	game->ea_path = extract_path(line, 3);
	if (!game->ea_path)
		exit_error(game);
	return (1);
}