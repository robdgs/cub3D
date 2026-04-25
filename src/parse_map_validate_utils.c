/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_validate_utils.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalucci <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 11:59:26 by asalucci          #+#    #+#             */
/*   Updated: 2026/04/24 11:59:29 by asalucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	element_nature(char e)
{
	if (e == ' ')
		return (SPACE);
	if (e == '\t')
		return (SPACE);
	if (e == '\r')
		return (SPACE);
	if (e == '1')
		return (WALL);
	if (e == '0')
		return (ROOM);
	if (e == 'N' || e == 'S' || e == 'E' || e == 'W')
		return (ROOM);
	if (e == 127)
		return (127);
	if (e == '\0')
		return (127);
	if (e == 31)
		return (127);
	return (0);
}

void	init_validation_vars(t_validation_vars *v)
{
	v->void_before = 1;
	v->room_before = 0;
	v->empty_line = 0;
	v->a = 0;
	v->b = 0;
}

int	col_skip_initial_spaces(char **map, t_validation_vars *v)
{
	while (map[v->a] && map[v->a][v->b]
		&& element_nature(map[v->a][v->b]) == SPACE)
	{
		while (map[v->a][v->b]
			&& (element_nature(map[v->a][v->b]) == SPACE
			|| map[v->a][v->b] == 127))
			(v->a)++;
		if (map[v->a][v->b] == 31)
		{
			v->a = 0;
			(v->b)++;
		}
	}
	return (0);
}

int	check_start_position(char **map)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j] != 127 && map[i][j] != '\0')
		{
			if (map[i][j] != '0' && element_nature(map[i][j]) == ROOM)
				count++;
			j++;
		}
		i++;
	}
	if (count != 1)
		return (ft_err("map must have exactly one player start position"));
	return (0);
}
