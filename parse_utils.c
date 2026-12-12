/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:00:00 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:41:21 by yussen           ###   ########.tr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_empty_line(char *line)
{
	int	i;

	if (!line)
		return (0);
	i = 0;
	while (line[i] == ' ' || (line[i] >= 9 && line[i] <= 13))
		i++;
	return (line[i] == '\0');
}

char	*skip_spaces(char *line)
{
	while (*line == ' ' || *line == '\t')
		line++;
	return (line);
}

char	*extract_path(char *line, size_t skip)
{
	size_t	start;
	size_t	end;

	start = skip;
	while (line[start] == ' ' || line[start] == '\t')
		start++;
	end = ft_strlen(line);
	while (end > start && (line[end - 1] == ' '
			|| (line[end - 1] >= 9 && line[end - 1] <= 13)))
		end--;
	return (ft_substr(line, start, end - start));
}

int	count_map_rows(t_game *game, char **lines, int start)
{
	int	rows;
	int	i;

	rows = 0;
	while (lines[start + rows])
		rows++;
	while (rows > 0 && is_empty_line(lines[start + rows - 1]))
		rows--;
	i = 0;
	while (i < rows)
	{
		if (is_empty_line(lines[start + i]))
			exit_error(game, "empty line inside the map");
		i++;
	}
	return (rows);
}
