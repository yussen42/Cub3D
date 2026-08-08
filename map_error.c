/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_error.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 21:19:35 by yussen            #+#    #+#             */
/*   Updated: 2026/08/08 21:19:35 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
		i++;
	while (i != 0)
	{
		i--;
		free(map[i]);
	}
	free(map);
}

void	error_map(t_game *game, int fd, char **map)
{
	write(2, "Error\n", 6);
	if (map)
		free_map(map);
	close(fd);
	free(game);
	exit(1);
}