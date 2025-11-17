/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_rays.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 11:16:32 by zel-yama          #+#    #+#             */
/*   Updated: 2025/09/04 15:18:11 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	render_and_draw_wall(t_map *data, double wall_distance, int ray_index)
{
	t_texture	*tex;

	set_texture(data, &tex);
	set_wall_dims(data, wall_distance, tex);
	adjust_tex_x(&data->player, tex);
	draw_wall(data, ray_index, tex);
}

double	find_close_wall(t_player *player, t_map *data, double ray_angle)
{
	double	ver_distance;
	double	hor_distance;

	ver_distance = vertical_intersection(player, data, ray_angle);
	hor_distance = horizontal_intersection(player, data, ray_angle);
	if (hor_distance < ver_distance)
	{
		player->find_horizontal = true;
		return (hor_distance);
	}
	else
	{
		player->hit_x = player->tmp_x;
		player->hit_y = player->tmp_y;
		player->find_horizontal = false;
		return (ver_distance);
	}
}

void	cast_rays(t_player *player, t_map *data)
{
	double	steps;
	double	ray_distance;
	int		i;
	double	fov_r;

	fov_r = degree_to_radian(FOV);
	steps = fov_r / WINDOW_W;
	player->ray_angle = player->rotate_angle - (fov_r / 2);
	i = 0;
	while (i < WINDOW_W)
	{
		player->ray_angle = normalize_angle(player->ray_angle);
		ray_distance = find_close_wall(player, data, player->ray_angle);
		render_and_draw_wall(data, ray_distance, i);
		player->ray_angle += steps;
		i++;
	}
}

void	my_put_pixel(t_map *data, int y, int x, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WINDOW_W || y >= WINDOW_H)
		return ;
	dst = data->data_add + (y * data->size_len + x * (data->bpp / 8));
	*(unsigned int *)dst = color;
}
