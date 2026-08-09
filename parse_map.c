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
		parse_color_line(line, game->floor_rgb);
	else if (id == ID_C)
		parse_color_line(line, game->ceil_rgb);
}

static void	copy_map_lines(t_game *game, char **lines, int start_index)
{
	// start_index'ten NULL'a kadar olan satirlari game->map'e
	// dokunmadan kopyala, game->rows / game->cols'u hesapla
}

int	parse_map(t_game *game, char **lines)
{
	// lines uzerinde gez:
	//  - is_empty_line ise atla
	//  - match_identifier ile tanidiysa dispatch_identifier'a yonlendir
	//  - tanimadiysa "map basladi" de, copy_map_lines'i cagir, dur
	// 6 identifier'in hepsi bulundu mu diye ayrica kontrol et
}
