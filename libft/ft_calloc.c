/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 10:12:07 by zogrir            #+#    #+#             */
/*   Updated: 2025/08/26 02:19:19 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static	void	ft_bzero(void *b, size_t len)
{
	unsigned char	*destination;

	destination = (unsigned char *)b;
	while (len > 0)
	{
		destination[len - 1] = 0;
		len--;
	}
}

void	*ft_calloc(size_t n, size_t size)
{
	void	*destination;

	if (size && n && (n * size) / size != n)
		return (NULL);
	destination = (void *)malloc(n * size);
	if (!destination)
		return (NULL);
	ft_bzero(destination, (n * size));
	return (destination);
}
