/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_raycast.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 10:47:15 by zel-yama          #+#    #+#             */
/*   Updated: 2025/09/03 09:49:02 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double	horizontal_intersection(t_player *player, t_map *data, double ray_angle)
{
	double	x_intersection;
	double	y_intersection;
	double	x_step;
	double	y_step;

	player->find_horizontal = false;
	y_intersection = floor(player->y / MAP_PIXEL) * MAP_PIXEL;
	if (is_angle_down(ray_angle))
		y_intersection += MAP_PIXEL;
	x_intersection = player->x + (y_intersection - player->y) / tan(ray_angle);
	hor_xstep_ystep(ray_angle, &y_step, &x_step);
	player->x_step = x_step;
	player->y_step = y_step;
	while (y_intersection < (MAP_PIXEL * data->map_height)
		&& y_intersection > 0.0 && x_intersection < (MAP_PIXEL
			* data->map_width) && x_intersection > 0.0)
	{
		if (while_one_ray_h(&x_intersection, &y_intersection, player, data))
			break ;
	}
	if (player->find_horizontal == false)
		return (INFINITY);
	return (distance_between_points(player->x,
			x_intersection, y_intersection, player->y));
}

double	vertical_intersection(t_player *player, t_map *data, double ray_angle)
{
	double	x_intersection;
	double	y_intersection;
	double	x_step;
	double	y_step;

	player->find_vertical = false;
	x_intersection = floor(player->x / MAP_PIXEL) * MAP_PIXEL;
	if (is_angle_right(ray_angle))
		x_intersection += MAP_PIXEL;
	y_intersection = player->y + (x_intersection - player->x) * tan(ray_angle);
	ver_xstep_ystep(ray_angle, &y_step, &x_step);
	player->x_step = x_step;
	player->y_step = y_step;
	while (y_intersection < (MAP_PIXEL * data->map_height)
		&& y_intersection > 0.0 && x_intersection < (MAP_PIXEL
			* data->map_width) && x_intersection > 0.0)
	{
		if (while_one_rays(&y_intersection, &x_intersection, data, player))
			break ;
	}
	if (player->find_vertical == false)
		return (INFINITY);
	return (distance_between_points(player->x, x_intersection,
			y_intersection, player->y));
}

void	cast_move(t_map *data)
{
	t_player	*player;
	double		new_x;
	double		new_y;
	double		tmp_rotation_angle;

	player = &data->player;
	new_x = player->x;
	new_y = player->y;
	if (player->side_move != 0)
	{
		new_x = player->x + (SPEED_WALK
				* cos(player->rotate_angle + (M_PI / 2))) * player->side_move;
		new_y = player->y + (SPEED_WALK
				* sin(player->rotate_angle + (M_PI / 2))) * player->side_move;
	}
	if (player->walk_dir != 0)
	{
		new_x = player->x + (cos(player->rotate_angle)
				* SPEED_WALK) * player->walk_dir;
		new_y = player->y + (sin(player->rotate_angle)
				* SPEED_WALK) * player->walk_dir;
	}
	check_is_wall(data, player, new_x, new_y);
	tmp_rotation_angle = player->rotate_angle + (player->turn_dir * SPEED_TURN);
	player->rotate_angle = normalize_angle(tmp_rotation_angle);
}

int	render(t_map *data)
{
	t_player	*player;

	player = &data->player;
	draw_sailing_and_floor(data);
	cast_move(data);
	cast_rays(player, data);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
	return (0);
}

void	draw_minimap(t_map *data)
{
	init_rendering(data);
	init_casting_data(data);
	mlx_loop_hook(data->mlx, render, data);
	mlx_hook(data->win, 2, 1L << 0, key_press, (void *)data);
	mlx_hook(data->win, 3, 1L << 0, key_release, (void *)data);
	mlx_hook(data->win, 17, 1L << 17, destroy_window, NULL);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
	mlx_loop(data->mlx);
}
