/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_msg.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 09:48:58 by zogrir            #+#    #+#             */
/*   Updated: 2025/08/27 12:07:37 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	error_msg(int flag)
{
	if (flag == ERR_ARG)
		ft_putstr_fd("Error\nUsage: ./cub3D <map.cub>\n", 2);
	else if (flag == ERR_EXTENTION)
		ft_putstr_fd("Error\nInvalid file extension\n", 2);
	else if (flag == ERR_FAILED)
		ft_putstr_fd("Error\nFailed to parse .cub file\n", 2);
	else if (flag == ERR_INVALID_EXT)
		ft_putstr_fd("Error\nTexture file must have a .xpm extension", 2);
	else if (flag == ERR_MAP_ALLOC)
		ft_putstr_fd("Error\nFailed to allocate memory for the map array.", 2);
	else if (flag == ERR_INVALID_COLOR)
		ft_putstr_fd("Error\nInvalid color format. Use: F/C R,G,B (0-255)", 2);
	else if (flag == ERR_INVALID_CHAR)
		ft_putstr_fd("Error\nInvalid char", 2);
	else if (flag == ERR_MLX)
		ft_putstr_fd("Error: MLX failed\n", 2);
	else if (flag == ERR_CONFIG)
		ft_putstr_fd("Error\nInvalid configuration parameters in cub.h\n", 2);
}
