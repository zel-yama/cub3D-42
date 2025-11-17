/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 08:49:00 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/16 08:01:00 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static bool	is_map_char(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static bool	is_map_char_two(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static bool	is_invalid_position(char **map, int x, int y)
{
	int	len_y;

	len_y = 0;
	while (map[len_y])
		len_y++;
	if (y == 0 || x == 0 || y == len_y - 1 || x >= (int)ft_strlen(map[y]) - 1)
		return (true);
	if (map[y][x] == '0' || is_map_char_two(map[y][x]))
	{
		if (x + 1 >= (int)ft_strlen(map[y])
			|| map[y][x + 1] == ' ' || map[y][x + 1] == '\0')
			return (true);
		if (x - 1 < 0 || map[y][x - 1] == ' ')
			return (true);
		if (y + 1 >= len_y || x >= (int)ft_strlen(map[y + 1])
			|| map[y + 1][x] == ' ')
			return (true);
		if (y - 1 < 0 || x >= (int)ft_strlen(map[y - 1])
			|| map[y - 1][x] == ' ')
			return (true);
	}
	return (false);
}

static bool	validate_cell(char **map, int x, int y, int *count)
{
	if (is_map_char_two(map[y][x]))
		(*count)++;
	if (is_map_char(map[y][x]) && is_invalid_position(map, x, y))
		return (false);
	return (true);
}

bool	validate_map(char **map)
{
	int	x;
	int	y;
	int	count;

	count = 0;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (!validate_cell(map, x, y, &count))
				return (false);
			x++;
		}
		y++;
	}
	if (count != 1)
		return (false);
	return (true);
}
