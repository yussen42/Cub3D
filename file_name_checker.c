/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_name_checker.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:54:54 by yussen            #+#    #+#             */
/*   Updated: 2026/08/07 19:54:54 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	file_name_checker(char *str)
{
	size_t	i;
	size_t	j;
	char	*extension;

	extension = ".cub";
	j = 0;
	if (ft_strlen(str) <= 4)
		return (0);
	i = ft_strlen(str) - 4;
	while (str[i])
	{
		if (str[i] != extension[j])
			return (0);
		i++;
		j++;
	}
	return (1);
}
