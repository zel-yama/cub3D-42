/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map_line2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 12:40:57 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/04 13:30:25 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	get_map_width(t_list *lines)
{
	int		max_width;
	int		len;
	char	*line;

	max_width = 0;
	while (lines)
	{
		line = (char *)lines->content;
		len = ft_strlen(line);
		if (len > max_width)
			max_width = len;
		lines = lines->next;
	}
	return (max_width);
}

static char	*copy_and_pad_line(char *line, int width)
{
	int		len;
	int		j;
	char	*res;

	len = ft_strlen(line);
	res = malloc(sizeof(char) * (width + 1));
	if (!res)
		return (NULL);
	j = 0;
	while (j < len && line[j] != '\n')
	{
		res[j] = line[j];
		j++;
	}
	while (j < width - 1)
		res[j++] = ' ';
	res[j] = '\0';
	return (res);
}

static bool	alloc_map(t_map *data)
{
	data->map = malloc(sizeof(char *) * (data->map_height + 1));
	if (!data->map)
		return (false);
	return (true);
}

bool	convert_map_list(t_map *data)
{
	t_list	*tmp;
	int		i;
	char	*line;

	data->map_height = ft_lstsize(data->map_lines);
	data->map_width = get_map_width(data->map_lines);
	if (!alloc_map(data))
		return (false);
	tmp = data->map_lines;
	i = 0;
	while (tmp)
	{
		line = (char *)tmp->content;
		data->map[i] = copy_and_pad_line(line, data->map_width);
		if (!data->map[i])
			return (false);
		tmp = tmp->next;
		i++;
	}
	data->map[i] = NULL;
	return (true);
}
