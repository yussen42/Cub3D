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
	if (game->floor_rgb[0] == -1)
		exit_error(game, "missing floor color (F)");
	if (game->ceil_rgb[0] == -1)
		exit_error(game, "missing ceiling color (C)");
}
/*
 * PARSING SIRASI - dikkat, sira onemli:
 * 1) read_map        -> dosyayi ham satirlara ayirir (game->lines)
 * 2) parse_map       -> identifier'lari isler, sonra:
 *      - 4 texture yolu geldi mi kontrol eder
 *      - check_missing_colors: F/C satiri hic gelmedi mi kontrol eder
 *        (sadece rgb[0]'a bakar, cunku init_defaults sadece rgb[0]'i
 *        -1 yapar; diger elemanlar calloc'tan 0 gelir)
 *      - copy_map_lines: game->map'i doldurur (map icinde bos satir
 *        varsa count_map_rows hata verir)
 *    parse_map bitince game->lines free edilir.
 * 3) check_diff_c    -> game->map'teki her karakter gecerli mi, tam 1
 *    oyuncu var mi; player_x/player_y/player_dir burada doldurulur
 * 4) flood_fill      -> map duvarlarla cevrili mi (en son, cunku
 *    map + player pozisyonu ikisi de hazir olmali). Oyuncunun
 *    ulasamadigi bolgeler de ayrica kontrol edilir.
 * 5) init_game       -> init_player, mlx, pencere, frame, renkler, texture
 * 6) the_game        -> hook'lar + mlx_loop
 */
