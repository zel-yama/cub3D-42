/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 07:56:14 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/18 15:15:04 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	main(int ac, char **av)
{
	t_map	data;

	if (ac != 2)
		return (error_msg(ERR_ARG), 1);
	if (WINDOW_H > 1440 || WINDOW_W > 2560 || FOV >= 180 || SPEED_WALK > 100
		|| FOV <= 0 || SPEED_TURN <= 0 || SPEED_TURN > (M_PI * 2))
		return (error_msg(ERR_CONFIG), 1);
	if (map_extension(av[1]) == false)
		return (error_msg(ERR_EXTENTION), 1);
	init_data(&data);
	if (!parse_file(av[1], &data))
	{
		cleanup_map_data(&data);
		return (error_msg(ERR_FAILED), 1);
	}
	cleanup_map_data(&data);
	return (0);
}
