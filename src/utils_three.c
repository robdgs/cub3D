/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_three.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 13:09:24 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/25 13:09:51 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

char	*ft_strchr(const char *s, int c)
{
	while ((char)c != *s)
	{
		if (!*s)
			return (0);
		s++;
	}
	return ((char *)s);
}

char	*ft_strdup(const char *s)
{
	size_t	i;
	char	*ds;
	char	*cs;

	cs = (char *)s;
	i = 0;
	while (cs[i] != '\0')
		i++;
	ds = (char *)malloc((sizeof (char)) * (i + 1));
	if (!ds)
		return (NULL);
	i = 0;
	while (cs[i] != '\0')
	{
		ds[i] = cs[i];
		i++;
	}
	ds[i] = '\0';
	return ((char *)ds);
}
