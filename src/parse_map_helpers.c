/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 12:07:05 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/26 18:06:19 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

void	ft_stfind(char **wrk, t_scene *sc, t_start_info *info)
{
	int	r;
	int	c;

	info->count = 0;
	r = 0;
	while (r < sc->grid_rows)
	{
		c = 0;
		while (c < sc->grid_cols)
		{
			if (ft_is_start(wrk[r][c]))
			{
				(info->count)++;
				info->row = r;
				info->col = c;
				wrk[r][c] = '0';
			}
			c++;
		}
		r++;
	}
}

void	ft_copy_padded_row(char *dst, char *src, int cols)
{
	size_t	src_len;

	src_len = ft_strlen(src);
	if ((int)src_len > cols)
		src_len = cols;
	ft_memcpy(dst, src, src_len);
	ft_memset(dst + src_len, ' ', cols - (int)src_len);
	dst[cols] = '\0';
}

char	**ft_pad_grid(char ***map, int rows, int cols)
{
	char	**out;
	int		r;

	out = malloc(sizeof(char *) * (rows + 1));
	if (!out)
		return (NULL);
	r = 0;
	while (r < rows)
	{
		out[r] = pad_line((*map)[r], cols);
		if (!out[r])
			return (NULL);
		r++;
	}
	out[r] = NULL;
	return (out);
}

char	*pad_line(char *line, int maxlen)
{
	char	*dst;
	int		i;

	dst = malloc(sizeof(char) * (maxlen + 1));
	if (!dst)
		return (NULL);
	i = 0;
	while (line[i])
	{
		dst[i] = line[i];
		i++;
	}
	while (i < maxlen)
		dst[i++] = 127;
	dst[i] = '\0';
	free(line);
	return (dst);
}
