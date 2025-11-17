/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_extention.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 10:20:29 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/04 13:29:23 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

bool	map_extension(const char *filename)
{
	const char	*dot;
	size_t		len;

	if (!filename)
		return (false);
	len = ft_strlen(filename);
	if (len < 4)
		return (false);
	dot = filename + len - 4;
	return (ft_strncmp(dot, ".cub", 4) == 0);
}

bool	is_duplicate_color(t_map *data, char type)
{
	if (type == 'F')
		return (data->floor_color.r != -1 || data->floor_color.g != -1
			|| data->floor_color.b != -1);
	else
		return (data->ceiling_color.r != -1 || data->ceiling_color.g != -1
			|| data->ceiling_color.b != -1);
}

bool	skip_empty_lines(int fd, char **line, int flag)
{
	while (*line && is_empty_line(*line) && flag == 0)
	{
		free(*line);
		*line = get_next_line(fd);
	}
	return (*line != NULL);
}

bool	process_texture_or_color(t_map *data, char *line, int *color_count)
{
	if (is_texture_line(line))
	{
		if (!parse_texture_line(data, line))
			return (false);
	}
	else if (is_color_line(line))
	{
		if (!parse_color_line(data, line))
			return (false);
		(*color_count)++;
	}
	else
		return (false);
	return (true);
}

bool	process_map_line(t_map *data, char *line)
{
	if (!is_line_valid(line))
		return (false);
	if (!add_map_line(data, line))
		return (false);
	return (true);
}
