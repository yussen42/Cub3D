/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_error.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 18:57:06 by yussen            #+#    #+#             */
/*   Updated: 2026/08/09 18:57:06 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	exit_error(t_game *game)
{
	write(2, "Error\n", 6);
	if (game)
	{
		if (game->map)
			free_map(game->map);
		free(game);
	}
	exit(1);
}