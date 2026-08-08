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

static int	match_identifier(char *line)
{
	// trim edilmis satirin NO/SO/WE/EA/F/C'den hangisiyle basladigini bul
	// bulamazsan ne dondurecegine karar ver (orn. -1)
}

static void	dispatch_identifier(t_game *game, char *line, int id)
{
	// id'ye gore parse_texture_line / parse_color_line'a yonlendir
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
