/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_empty_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:59:22 by zogrir            #+#    #+#             */
/*   Updated: 2025/08/31 18:49:37 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

bool	is_empty_line(const char *line)
{
	if (!line)
		return (true);
	while (*line)
	{
		if (*line != ' ' && *line != '\t' && *line != '\n'
			&& *line != '\v' && *line != '\f' && *line != '\r')
			return (false);
		line++;
	}
	return (true);
}

void	find_player_position(t_map *data)
{
	int	i;
	int	j;

	i = 0;
	while (data->map[i])
	{
		j = 0;
		while (data->map[i][j])
		{
			if (ft_strchr("NSEW", data->map[i][j]))
			{
				data->player.x = j;
				data->player.y = i;
				data->player_dir = data->map[i][j];
				data->map[i][j] = '0';
				return ;
			}
			j++;
		}
		i++;
	}
}

void	skip_spaces(const char **line)
{
	while (ft_isspace(**line))
		(*line)++;
}

bool	is_valid_color_prefix(const char *line)
{
	return ((*line == 'F' || *line == 'C') && ft_isspace(line[1]));
}

bool	process_color_number(const char **line, int *i, int *num_count)
{
	const char	*str;

	str = *line;
	if (!ft_isdigit(str[*i]))
		return (false);
	while (ft_isdigit(str[*i]))
		(*i)++;
	(*num_count)++;
	if (*num_count < 3)
	{
		if (str[*i] != ',')
			return (false);
		(*i)++;
	}
	return (true);
}
