/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 08:11:15 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/15 10:47:41 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	load_texture(t_map *data, t_texture *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(data->mlx, path,
			&tex->width, &tex->height);
	if (!tex->img)
	{
		error_msg(ERR_MLX);
		exit(1);
	}
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp,
			&tex->line_len, &tex->endian);
	if (!tex->addr)
	{
		error_msg(ERR_MLX);
		exit(1);
	}
}

void	init_casting_data(t_map *data)
{
	if (data->player_dir == 'N')
		data->player.rotate_angle = degree_to_radian(270.0);
	else if (data->player_dir == 'E')
		data->player.rotate_angle = degree_to_radian(0.0);
	else if (data->player_dir == 'W')
		data->player.rotate_angle = degree_to_radian(180.0);
	else if (data->player_dir == 'S')
		data->player.rotate_angle = degree_to_radian(90.0);
	load_texture(data, &data->no_texx, data->no_tex);
	load_texture(data, &data->so_texx, data->so_tex);
	load_texture(data, &data->ea_texx, data->ea_tex);
	load_texture(data, &data->we_texx, data->we_tex);
	data->player.x = (data->player.x + 0.5) * MAP_PIXEL;
	data->player.y = (data->player.y + 0.5) * MAP_PIXEL;
	if (!check_the_wall(data, data->player.x - 5, data->player.y))
		data->player.x += SPEED_WALK;
	if (!check_the_wall(data, data->player.x + 5, data->player.y))
		data->player.x -= SPEED_WALK;
	if (!check_the_wall(data, data->player.x, data->player.y - 5))
		data->player.y += SPEED_WALK;
	if (!check_the_wall(data, data->player.x, data->player.y + 5))
		data->player.y -= SPEED_WALK;
	data->player.side_move = 0;
	data->player.turn_dir = 0;
	data->player.walk_dir = 0;
}

void	init_rendering(t_map *data)
{
	data->mlx = mlx_init();
	data->win = mlx_new_window(data->mlx, WINDOW_W, WINDOW_H, "cub3D");
	data->img = mlx_new_image(data->mlx, WINDOW_W, WINDOW_H);
	if (!data->mlx || !data->win || !data->img)
	{
		error_msg(ERR_MLX);
		exit(1);
	}
	data->data_add = mlx_get_data_addr(data->img, &data->bpp,
			&data->size_len, &data->endian);
	if (!data->data_add)
	{
		error_msg(ERR_MLX);
		exit(1);
	}
}
