/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_help.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 08:47:40 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/18 14:07:04 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	key_release(int key, t_map *data)
{
	t_player	*player;

	player = &data->player;
	if (key == UP || key == KEY_W || key == DOWN || key == KEY_S)
		player->walk_dir = 0;
	if (key == LEFT || key == RIGHT)
		player->turn_dir = 0;
	if (key == KEY_A || key == KEY_D)
		player->side_move = 0;
	return (0);
}

int	destroy_window(int in)
{
	(void)in;
	exit(0);
}

int	while_one_ray_h(double *x_intersection,
	double *y_intersection, t_player *player, t_map *data)
{
	int	y_check;

	y_check = 0;
	if (is_angle_up(player->ray_angle))
		y_check = 1;
	if (!check_the_wall(data, *x_intersection, (*y_intersection - y_check)))
	{
		player->hit_x = *x_intersection;
		player->hit_y = *y_intersection;
		player->find_horizontal = true;
		return (1);
	}
	else
	{
		*x_intersection += player->x_step;
		*y_intersection += player->y_step;
	}
	return (0);
}

int	check_the_wall(t_map *data, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)(x) / MAP_PIXEL;
	map_y = (int)(y) / MAP_PIXEL;
	if (map_x < 0 || map_y < 0
		|| map_x >= data->map_width || map_y >= data->map_height)
	{
		return (0);
	}
	return (data->map[map_y][map_x] != '1');
}

void	check_is_wall(t_map *data, t_player *player, double new_x, double new_y)
{
	int	map_x;
	int	map_y;

	map_y = new_y;
	map_x = new_x;
	if (!check_the_wall(data, new_x - SPEED_WALK / 2, new_y))
		return ;
	if (!check_the_wall(data, new_x + SPEED_WALK / 2, new_y))
		return ;
	if (!check_the_wall(data, new_x, new_y - SPEED_WALK / 2))
		return ;
	if (!check_the_wall(data, new_x, new_y + SPEED_WALK / 2))
		return ;
	map_x = new_x / MAP_PIXEL;
	map_y = new_y / MAP_PIXEL;
	if (data->map[map_y][map_x] != '1')
	{
		player->y = new_y;
		player->x = new_x;
	}
}
