/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_rays_tools.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 00:45:16 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/09 16:19:59 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	set_wall_dims(t_map *data, double wall_distance, t_texture *tex)
{
	double		angle_diff;
	double		corrected_dist;
	double		wall_height;

	angle_diff = data->player.ray_angle - data->player.rotate_angle;
	corrected_dist = wall_distance * cos(angle_diff);
	wall_height = (MAP_PIXEL / corrected_dist)
		* ((WINDOW_W / 2) / tan(degree_to_radian(FOV) / 2));
	tex->draw_start = (WINDOW_H / 2) - (wall_height / 2);
	tex->draw_end = (WINDOW_H / 2) + (wall_height / 2);
}

void	set_texture(t_map *data, t_texture **tex)
{
	if (data->player.find_horizontal)
	{
		if (is_angle_up(data->player.ray_angle))
			*tex = &data->no_texx;
		else
			*tex = &data->so_texx;
	}
	else
	{
		if (is_angle_right(data->player.ray_angle))
			*tex = &data->ea_texx;
		else
			*tex = &data->we_texx;
	}
}

void	adjust_tex_x(t_player *player, t_texture *tex)
{
	float	wall_x;

	if (player->find_horizontal)
		wall_x = fmod(player->hit_x, MAP_PIXEL);
	else
		wall_x = fmod(player->hit_y, MAP_PIXEL);
	tex->tex_x = (int)wall_x;
}

void	draw_wall(t_map *data, int ray_index, t_texture *tex)
{
	float	tex_step;
	float	tex_pos;
	int		y;
	int		color;

	tex_step = (float)tex->height / (tex->draw_end - tex->draw_start);
	tex_pos = 0;
	y = tex->draw_start;
	while (y < tex->draw_end)
	{
		color = *(int *)(tex->addr
				+ ((int)tex_pos % tex->height * tex->line_len)
				+ (tex->tex_x * (tex->bpp / 8)));
		my_put_pixel(data, y, ray_index, color);
		tex_pos += tex_step;
		y++;
	}
}
