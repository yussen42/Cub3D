/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_missing_colors.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 19:29:20 by yussen            #+#    #+#             */
/*   Updated: 2026/08/09 19:29:20 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	check_missing_colors(t_game *game)
{
	if (game->floor_rgb[0] == -1 && game->floor_rgb[1] == -1
		&& game->floor_rgb[2] == -1)
		exit_error(game);
	if (game->ceil_rgb[0] == -1 && game->ceil_rgb[1] == -1
		&& game->ceil_rgb[2] == -1)
		exit_error(game);
}
/*
 * PARSING SIRASI - dikkat, sira onemli:
 * 1) read_map        -> dosyayi ham satirlara ayirir (lines)
 * 2) parse_map        -> identifier'lari isler, game->map'i doldurur
 * 3) check_missing_colors -> F/C satiri hic gelmedi mi kontrol eder
 *    (parse_map bittikten SONRA cagrilmali, cunku floor_rgb/ceil_rgb
 *    ancak parse_map calisinca doldurulur - erken cagirirsan hep
 *    hata verir cunku init_game'de hepsi -1 baslatilmisti)
 * 4) check_diff_c     -> game->map'teki her karakter gecerli mi
 *    (bu da game->map dolu olduktan SONRA calismali, yani
 *    copy_map_lines/parse_map bittikten sonra)
 * 5) flood_fill       -> map duvarlarla cevrili mi (en son, cunku
 *    map + player pozisyonu ikisi de hazir olmali)
 */