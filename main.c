/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 02:15:44 by yussen            #+#    #+#             */
/*   Updated: 2026/07/30 02:15:44 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int ac, char **av)
{
	t_game	*game;
	int		fd;
	char	**lines;

	if (ac != 2)
	{
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd("usage: ./cub3D <map.cub>\n", 2);
		return (1);
	}
	if (!file_name_checker(av[1]))
	{
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd("map file must have .cub extension\n", 2);
		return (1);
	}
	game = (t_game *)malloc(sizeof(t_game));
	if (!game)
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	game->no_path = NULL;
	game->so_path = NULL;
	game->we_path = NULL;
	game->ea_path = NULL;
	game->floor_rgb[0] = -1;
	game->ceil_rgb[0] = -1;
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
	{
		free(game);
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd("could not open file\n", 2);
		return (1);
	}
	lines = read_map(fd, game);
	close(fd);
	parse_map(game, lines);
	check_missing_colors(game);
	check_diff_c(game);
	// flood_fill(game); -- henuz yazilmadi, eklenince buraya acilacak
	free_map(lines);
	ft_putstr_fd("parsing OK\n", 1);
	free_map(game->map);
	free(game);
	return (0);
}
