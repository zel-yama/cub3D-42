/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_cast1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 10:01:52 by zel-yama          #+#    #+#             */
/*   Updated: 2025/08/22 15:15:12 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double	normalize_angle(double angle)
{
	if (angle > (2 * M_PI))
		angle = fmod(angle, (M_PI * 2));
	if (angle < 0)
		angle += (2 * M_PI);
	return (angle);
}

double	distance_between_points(double x, double x2, double y1, double y)
{
	return (sqrt((x2 - x) * (x2 - x) + (y1 - y) * (y1 - y)));
}

void	ver_xstep_ystep(double ray_angle, double *y_step, double *x_step)
{
	*x_step = MAP_PIXEL;
	if (is_angle_left(ray_angle))
		*x_step *= -1;
	*y_step = MAP_PIXEL * my_tan(ray_angle);
	if ((is_angle_up(ray_angle) && *y_step > 0)
		|| (is_angle_down(ray_angle) && *y_step < 0))
		*y_step *= -1;
}

int	while_one_rays(double *y_intersection,
	double *x_intersection, t_map *data, t_player *player)
{
	int	x_check;

	x_check = 0;
	if (is_angle_left(player->ray_angle))
		x_check = 1;
	if (!check_the_wall(data, (*x_intersection - x_check), *y_intersection))
	{
		player->tmp_x = *x_intersection;
		player->tmp_y = *y_intersection;
		player->find_vertical = true;
		return (1);
	}
	else
	{
		*y_intersection += player->y_step;
		*x_intersection += player->x_step;
	}
	return (0);
}

void	hor_xstep_ystep(double ray_angle, double *y_step, double *x_step)
{
	*y_step = MAP_PIXEL;
	if (is_angle_up(ray_angle))
		*y_step *= -1;
	*x_step = MAP_PIXEL / my_tan(ray_angle);
	if ((is_angle_right(ray_angle) && *x_step < 0) || (
			is_angle_left(ray_angle) && *x_step > 0))
		*x_step *= -1;
}
