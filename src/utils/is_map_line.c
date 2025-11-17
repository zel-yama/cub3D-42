/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map_line.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 09:58:44 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/18 11:46:21 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	ft_isascii(int c)
{
	return (c >= 0 && c <= 127);
}

bool	ft_isspace(char c)
{
	return (c == ' ' || c == '\n');
}

bool	is_map_line(char *line)
{
	while (*line)
	{
		if (ft_strchr(" 01NSEW", *line))
			return (true);
		line++;
	}
	return (false);
}

bool	add_map_line(t_map *data, char *line)
{
	t_list	*new_node;

	new_node = ft_lstnew(ft_strdup(line));
	if (!new_node)
		return (false);
	ft_lstadd_back(&data->map_lines, new_node);
	return (true);
}

char	*ft_strip_newline(char *line)
{
	size_t	len;

	if (!line)
		return (NULL);
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		return (ft_substr(line, 0, len - 1));
	return (ft_strdup(line));
}
