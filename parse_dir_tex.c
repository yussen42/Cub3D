/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_dir_tex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/01 18:21:45 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:41:05 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	set_path(t_game *game, char **dst, char *line)
{
	if (*dst)
		exit_error(game, "duplicate texture identifier (NO, SO, WE or EA)");
	*dst = extract_path(line, 2);
	if (!*dst)
		exit_error(game, "memory allocation failed");
	if (!**dst)
		exit_error(game, "texture path is empty");
	if (!file_name_checker(*dst, ".xpm"))
		exit_error(game, "texture file must have .xpm extension");
	return (1);
}

int	parse_no(t_game *game, char *line)
{
	return (set_path(game, &game->no_path, line));
}

int	parse_so(t_game *game, char *line)
{
	return (set_path(game, &game->so_path, line));
}

int	parse_we(t_game *game, char *line)
{
	return (set_path(game, &game->we_path, line));
}

int	parse_ea(t_game *game, char *line)
{
	return (set_path(game, &game->ea_path, line));
}
