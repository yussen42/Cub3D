/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color_line.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 16:18:20 by yussen            #+#    #+#             */
/*   Updated: 2026/09/03 16:18:20 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	parse_one_number(char *line, int *i)
{
	int	n;
	int	has_digit;

	n = 0;
	has_digit = 0;
	while (line[*i] >= '0' && line[*i] <= '9')
	{
		n = n * 10 + (line[*i] - '0');
		if (n > 255)
			return (-1);
		has_digit = 1;
		(*i)++;
	}
	if (!has_digit)
		return (-1);
	return (n);
}

static int	next_component(char *line, int *i, int last)
{
	int	n;

	n = parse_one_number(line, i);
	if (n < 0)
		return (-1);
	if (!last)
	{
		if (line[*i] != ',')
			return (-1);
		(*i)++;
	}
	else if (line[*i] == '\r')
		(*i)++;
	if (last && line[*i] != '\0' && line[*i] != '\n')
		return (-1);
	return (n);
}

int	parse_color_line(char *line, int rgb[3])
{
	int	i;
	int	n;

	i = 2;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	n = next_component(line, &i, 0);
	if (n < 0)
		return (0);
	rgb[0] = n;
	n = next_component(line, &i, 0);
	if (n < 0)
		return (0);
	rgb[1] = n;
	n = next_component(line, &i, 1);
	if (n < 0)
		return (0);
	rgb[2] = n;
	return (1);
}
