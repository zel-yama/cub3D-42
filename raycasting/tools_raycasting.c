/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools_raycasting.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 15:01:41 by zel-yama          #+#    #+#             */
/*   Updated: 2025/08/26 02:25:01 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	is_angle_down(double angle)
{
	if (angle > 0 && angle < M_PI)
		return (1);
	return (0);
}

int	is_angle_left(double angle)
{
	return (angle > M_PI / 2 && angle < 3 * M_PI / 2);
}

int	is_angle_up(double angle)
{
	return (angle > M_PI && angle < (2 * M_PI));
}

int	is_angle_right(double angle)
{
	return (!is_angle_left(angle));
}

int	key_press(int key, t_map *data)
{
	t_player	*player;

	player = &data->player;
	if (key == ESC)
	{
		mlx_destroy_window(data->mlx, data->win);
		exit(0);
	}
	if (key == UP || key == KEY_W)
		player->walk_dir = +1;
	else if (key == DOWN || key == KEY_S)
		player->walk_dir = -1;
	if (key == RIGHT)
		player->turn_dir = +1;
	if (key == LEFT)
		player->turn_dir = -1;
	if (key == KEY_D)
		player->side_move = +1;
	if (key == KEY_A)
		player->side_move = -1;
	return (0);
}
