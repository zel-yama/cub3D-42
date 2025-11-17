/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaning.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 13:12:56 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/06 09:49:54 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	cleanup_map_data(t_map *data)
{
	int		i;
	t_list	*tmp;

	if (data->no_tex)
		free(data->no_tex);
	if (data->so_tex)
		free(data->so_tex);
	if (data->ea_tex)
		free(data->ea_tex);
	if (data->we_tex)
		free(data->we_tex);
	if (data->map)
	{
		i = 0;
		while (i < data->map_height)
			free(data->map[i++]);
		free(data->map);
	}
	while (data->map_lines)
	{
		tmp = data->map_lines->next;
		free(data->map_lines->content);
		free(data->map_lines);
		data->map_lines = tmp;
	}
}

void	free_string_array(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
