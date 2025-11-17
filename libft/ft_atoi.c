/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 15:51:17 by zel-yama          #+#    #+#             */
/*   Updated: 2025/08/29 15:51:17 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

static int	ft_long_number(long long result, char current_digit, int sign)
{
	if (result > 214748364 || (result == 214748364 && current_digit - '0' > 7))
	{
		if (sign == 1)
			return (-1);
		if (current_digit - '0' > 8)
			return (0);
		return (0);
	}
	return (1);
}

int	ft_atoi(const char *s)
{
	int					i;
	int					sign;
	int long long		result;

	i = 0;
	sign = 1;
	result = 0;
	while ((s[i] >= 9 && s[i] <= 13) || s[i] == 32)
		i++;
	if (s[i] == '-')
	{
		i++;
		sign = -1;
	}
	else if (s[i] == '+')
		i++;
	while (ft_isdigit(s[i]))
	{
		if (ft_long_number(result, s[i], sign) != 1)
			return (ft_long_number(result, s[i], sign));
		result = result * 10 + (s[i] - '0');
		i++;
	}
	return ((int)result * sign);
}
