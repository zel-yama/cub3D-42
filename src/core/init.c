/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:30:31 by zogrir            #+#    #+#             */
/*   Updated: 2025/08/23 08:48:11 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	init_data(t_map *data)
{
	data->no_tex = NULL;
	data->so_tex = NULL;
	data->ea_tex = NULL;
	data->we_tex = NULL;
	data->floor_color.r = -1;
	data->floor_color.g = -1;
	data->floor_color.b = -1;
	data->ceiling_color.r = -1;
	data->ceiling_color.g = -1;
	data->ceiling_color.b = -1;
	data->map = NULL;
	data->map_lines = NULL;
	data->map_width = 0;
	data->map_height = 0;
	data->player.x = -1;
	data->player.y = -1;
	data->player_dir = 0;
	data->mlx = NULL;
	data->win = NULL;
	data->img = NULL;
	data->data_add = NULL;
	data->bpp = 0;
	data->size_len = 0;
	data->endian = 0;
}
