/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:50:40 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/06 10:15:51 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

bool	is_line_valid(const char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!ft_isascii(line[i]) && line[i] != 1)
			return (false);
		if (!ft_strchr(" 01NSEW", line[i])
			&& (line[i] >= 32 && line[i] <= 126))
			return (false);
		i++;
	}
	return (true);
}

bool	process_config_lines(int fd, t_map *data, int *color_count)
{
	char	*line;
	int		flag;

	(1) && (flag = 0, line = get_next_line(fd));
	while (line)
	{
		if (!skip_empty_lines(fd, &line, flag))
			break ;
		if ((is_texture_line(line) || is_color_line(line)) && flag != 1)
		{
			if (!process_texture_or_color(data, line, color_count))
				return (free(line), false);
		}
		else if (is_map_line(line))
		{
			flag = 1;
			if (!process_map_line(data, line))
				return (free(line), false);
		}
		else
			return (free(line), false);
		free(line);
		line = get_next_line(fd);
	}
	return (true);
}

bool	process_file_lines(int fd, t_map *data)
{
	int	color_count;

	color_count = 0;
	if (!process_config_lines(fd, data, &color_count))
		return (false);
	if (color_count < 2)
		return (false);
	return (true);
}

bool	parse_file(const char *filename, t_map *data)
{
	int		fd;
	bool	success;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (error_msg(ERR_FAILED), false);
	success = process_file_lines(fd, data);
	close(fd);
	if (!success)
		return (false);
	if (!convert_map_list(data))
		return (error_msg(ERR_MAP_ALLOC), false);
	if (!validate_map(data->map))
		return (false);
	find_player_position(data);
	draw_minimap(data);
	return (true);
}
