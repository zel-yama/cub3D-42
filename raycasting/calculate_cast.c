/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_cast.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 11:56:19 by zel-yama          #+#    #+#             */
/*   Updated: 2025/08/26 02:24:40 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double	my_tan(double angle)
{
	double	my_angle;

	my_angle = tan(angle);
	if (fabs(my_angle) < 0.0001)
		return (0.0001);
	return (my_angle);
}

double	degree_to_radian(double degree)
{
	return (degree * (M_PI / 180.0));
}

double	radian_to_degree(double radian)
{
	return (radian * (180 / M_PI));
}

double	max_value(int x, int y)
{
	return (fmax(abs(x), abs(y)));
}

void	draw_sailing_and_floor(t_map *data)
{
	int	y;
	int	x;

	x = 0;
	while (x < (WINDOW_H / 2))
	{
		y = 0;
		while (y < WINDOW_W)
		{
			my_put_pixel(data, x, y, data->ceiling_color.color);
			y++;
		}
		x++;
	}
	while (x < WINDOW_H)
	{
		y = 0;
		while (y < WINDOW_W)
		{
			my_put_pixel(data, x, y, data->floor_color.color);
			y++;
		}
		x++;
	}
}
