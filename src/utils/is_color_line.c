/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_color_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 15:52:10 by zel-yama          #+#    #+#             */
/*   Updated: 2025/08/29 15:52:10 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

bool	validate_rgb_values(int r, int g, int b)
{
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		error_msg(ERR_INVALID_COLOR);
		return (false);
	}
	return (true);
}

void	set_final_color(t_color *color)
{
	color->color = ((unsigned int)color->r << 16)
		| ((unsigned int)color->g << 8)
		| (unsigned int)color->b;
}

bool	parse_rgb_values(t_map *data, char **rgb, char type)
{
	int	r;
	int	g;
	int	b;

	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (!validate_rgb_values(r, g, b))
		return (false);
	if (type == 'F')
	{
		data->floor_color.r = r;
		data->floor_color.g = g;
		data->floor_color.b = b;
		set_final_color(&data->floor_color);
	}
	else
	{
		data->ceiling_color.r = r;
		data->ceiling_color.g = g;
		data->ceiling_color.b = b;
		set_final_color(&data->ceiling_color);
	}
	return (true);
}

bool	is_color_line(const char *line)
{
	int	i;
	int	num_count;

	if (!line)
		return (false);
	skip_spaces(&line);
	if (!is_valid_color_prefix(line))
		return (false);
	line += 2;
	skip_spaces(&line);
	num_count = 0;
	i = 0;
	while (num_count < 3)
	{
		if (!process_color_number(&line, &i, &num_count))
			return (false);
	}
	while (ft_isspace(line[i]))
		i++;
	return (line[i] == '\0');
}

bool	parse_color_line(t_map *data, char *line)
{
	char	*ptr;
	char	type;
	char	**rgb;
	int		i;

	i = 0;
	ptr = line;
	while (ft_isspace(*ptr))
		ptr++;
	type = *ptr++;
	while (ft_isspace(*ptr))
		ptr++;
	if (is_duplicate_color(data, type))
		return (error_msg(ERR_CONFIG), false);
	rgb = ft_split(ptr, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2])
		return (error_msg(ERR_INVALID_COLOR), false);
	if (!parse_rgb_values(data, rgb, type))
		return (free_string_array(rgb), false);
	free_string_array(rgb);
	return (true);
}
