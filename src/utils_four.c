/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 11:57:32 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/26 18:13:24 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

static int	ft_isspace(char c)
{
	if ((c >= 9 && c <= 13) || c == 32)
		return (1);
	return (0);
}

static int	ft_digit(char c, int base)
{
	int	val;

	if (c >= '0' && c <= '9')
		val = c - '0';
	else if (c >= 'a' && c <= 'z')
		val = c - 'a' + 10;
	else if (c >= 'A' && c <= 'Z')
		val = c - 'A' + 10;
	else
		return (-1);
	if (val >= base)
		return (-1);
	return (val);
}

static const char	*ft_base(const char *s, int *base)
{
	if (*base == 0)
	{
		if (*s == '0')
		{
			if (s[1] == 'x' || s[1] == 'X')
			{
				*base = 16;
				return (s + 2);
			}
			*base = 8;
			return (s + 1);
		}
		*base = 10;
	}
	else if (*base == 16 && *s == '0'
		&& (s[1] == 'x' || s[1] == 'X'))
		return (s + 2);
	return (s);
}

static long	ft_convert(const char *s, int base, char **end, int sign)
{
	long	res;
	int		d;

	res = 0;
	d = ft_digit(*s, base);
	while (d != -1)
	{
		if (res > (9223372036854775807 - d) / base)
		{
			if (end)
				*end = (char *)s;
			if (sign == -1)
				return (-9223372036854775807 - 1);
			return (9223372036854775807);
		}
		res = res * base + d;
		s++;
		d = ft_digit(*s, base);
	}
	if (end)
		*end = (char *)s;
	return (res * sign);
}

long	ft_strtol(const char *nptr, char **endptr, int base)
{
	const char	*s;
	int			sign;

	s = nptr;
	sign = 1;
	while (ft_isspace(*s))
		s++;
	if (*s == '+' || *s == '-')
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	s = ft_base(s, &base);
	return (ft_convert(s, base, endptr, sign));
}
