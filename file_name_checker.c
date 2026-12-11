/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_name_checker.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:54:54 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:39:58 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	file_name_checker(char *str, char *ext)
{
	size_t	len;
	size_t	ext_len;

	len = ft_strlen(str);
	ext_len = ft_strlen(ext);
	if (len <= ext_len)
		return (0);
	if (str[len - ext_len - 1] == '/')
		return (0);
	if (ft_strncmp(str + len - ext_len, ext, ext_len) != 0)
		return (0);
	return (1);
}
