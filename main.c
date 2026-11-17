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

static void	check_args(int ac, char **av)
{
	if (ac != 2)
		exit_error(NULL, "usage: ./cub3D <map.cub>");
	if (!file_name_checker(av[1], ".cub"))
		exit_error(NULL, "map file must have .cub extension");
}

static t_game	*init_defaults(void)
{
	t_game	*game;

	game = (t_game *)ft_calloc(1, sizeof(t_game));
	if (!game)
		exit_error(NULL, "memory allocation failed");
	game->floor_rgb[0] = -1;
	game->ceil_rgb[0] = -1;
	return (game);
}

static void	open_and_parse(t_game *game, char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		exit_error(game, "could not open map file");
	game->lines = read_map(fd, game);
	close(fd);
	parse_map(game, game->lines);
	free_map(game->lines);
	game->lines = NULL;
}

static void	check_error(t_game *game)
{
	check_diff_c(game);
	flood_fill(game);
}

int	main(int ac, char **av)
{
	t_game	*game;

	check_args(ac, av);
	game = init_defaults();
	open_and_parse(game, av[1]);
	check_error(game);
	init_game(game);
	the_game(game);
	return (0);
}
