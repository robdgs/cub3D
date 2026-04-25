/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_validate_rows.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalucci <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 11:59:15 by asalucci          #+#    #+#             */
/*   Updated: 2026/04/24 11:59:17 by asalucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	row_empty_line_in_map(char **map, t_validation_vars *v)
{
	(v->b) = 0;
	while (map[v->a][v->b] && (element_nature(map[v->a][v->b]) == SPACE))
		(v->b)++;
	if (map[v->a][v->b] == '\0' || map[v->a][v->b] == 127)
	{
		v->empty_line = 1;
		(v->a)++;
		return (1);
	}
	return (0);
}

int	row_check_problems(char **map, t_validation_vars *v)
{
	if (!element_nature(map[v->a][v->b]))
		return (ft_err("forbidden element in map"));
	if (v->void_before && element_nature(map[v->a][v->b]) == ROOM)
		return (ft_err("map is not surrounded by walls. Gap left"));
	if (v->room_before && (element_nature(map[v->a][v->b]) == SPACE
		|| map[v->a][v->b] == 127))
		return (ft_err("map is not surrounded by walls. Gap right"));
	return (0);
}

int	cell_check(char **map, t_validation_vars *v)
{
	(v->b) = 0;
	v->void_before = 1;
	while (map[v->a][v->b] != 127 && map[v->a][v->b] != '\0')
	{
		if (row_check_problems(map, v))
			return (1);
		if (element_nature(map[v->a][v->b]) == SPACE || map[v->a][v->b] == 127)
		{
			v->void_before = 1;
			v->room_before = 0;
		}
		if (map[v->a][v->b] == '1')
		{
			v->void_before = 0;
			v->room_before = 0;
		}
		if (element_nature(map[v->a][v->b]) == ROOM)
		{
			v->void_before = 0;
			v->room_before = 1;
		}
		(v->b)++;
	}
	return (0);
}

int	check_map_rows(char **map)
{
	t_validation_vars	*v;

	v = (t_validation_vars *)malloc(sizeof(t_validation_vars));
	if (!v)
		return (ft_err("malloc failed"));
	init_validation_vars(v);
	while (map[v->a])
	{
		if (row_empty_line_in_map(map, v))
			continue ;
		if (v->empty_line && !(element_nature(map[v->a][v->b]) == SPACE
			|| map[v->a][v->b] == 127 || map[v->a][v->b] == 31))
			return (free(v), ft_err("elements after the map are forbidden"));
		if (cell_check(map, v))
			return (free(v), 1);
		if (v->room_before && (map[v->a][v->b] == 127
			|| map[v->a][v->b] == '\0'))
			return (free(v),
				ft_err("map is not surrounded by walls. Gap right"));
		(v->a)++;
	}
	return (free(v), 0);
}
