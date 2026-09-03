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
	{
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd("usage: ./cub3D <map.cub>\n", 2);
		exit(1);
	}
	if (!file_name_checker(av[1]))
	{
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd("map file must have .cub extension\n", 2);
		exit(1);
	}
}

static t_game	*init_defaults(void)
{
	t_game	*game;

	game = (t_game *)malloc(sizeof(t_game));
	if (!game)
	{
		ft_putstr_fd("Error\n", 2);
		exit(1);
	}
	game->no_path = NULL;
	game->so_path = NULL;
	game->we_path = NULL;
	game->ea_path = NULL;
	game->floor_rgb[0] = -1;
	game->ceil_rgb[0] = -1;
	return (game);
}

static char	**open_and_parse(t_game *game, char *path)
{
	int		fd;
	char	**lines;

	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		free(game);
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd("could not open file\n", 2);
		exit(1);
	}
	lines = read_map(fd, game);
	close(fd);
	parse_map(game, lines);
	return (lines);
}

static void	check_error(t_game *game)
{
	check_missing_colors(game);
	check_diff_c(game);
	flood_fill(game);
}

int	main(int ac, char **av)
{
	t_game	*game;
	char	**lines;

	check_args(ac, av);
	game = init_defaults();
	lines = open_and_parse(game, av[1]);
	check_error(game);
	free_map(lines);
	ft_putstr_fd("parsing OK\n", 1);
	free_map(game->map);
	free(game);
	return (0);
}
