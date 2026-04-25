/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_validate_cols.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asalucci <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 11:59:04 by asalucci          #+#    #+#             */
/*   Updated: 2026/04/24 11:59:07 by asalucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	col_empty_line_in_map(char **map, t_validation_vars *v)
{
	v->a = 0;
	while (map[v->a][v->b]
		&& (element_nature(map[v->a][v->b]) == SPACE
		|| map[v->a][v->b] == 127))
		(v->a)++;
	if (map[v->a][v->b] == 31)
	{
		v->empty_line = 1;
		(v->b)++;
		return (1);
	}
	return (0);
}

int	col_check_empty_line_rules(char **map, t_validation_vars *v)
{
	if (v->empty_line
		&& !(element_nature(map[v->a][v->b]) == SPACE
		|| map[v->a][v->b] == 127
		|| map[v->a][v->b] == 31
		|| map[v->a][v->b] == '\0'))
		return (ft_err("the map must remain 4-connected. \
Forbidden elements to the right of the map area"));
	return (0);
}

int	col_check_problems(char **map, t_validation_vars *v)
{
	if (!element_nature(map[v->a][v->b]))
		return (ft_err("forbidden element in map"));
	if (v->void_before && element_nature(map[v->a][v->b]) == ROOM)
		return (ft_err("map is not surrounded by walls. Gap above"));
	if (v->room_before
		&& (element_nature(map[v->a][v->b]) == SPACE
		|| map[v->a][v->b] == 127))
		return (ft_err("map is not surrounded by walls. Gap below"));
	return (0);
}

void	col_record_cell_type(char **map, t_validation_vars *v)
{
	if (element_nature(map[v->a][v->b]) == SPACE
		|| map[v->a][v->b] == 127)
	{
		v->void_before = 1;
		v->room_before = 0;
	}
	else if (map[v->a][v->b] == '1')
	{
		v->void_before = 0;
		v->room_before = 0;
	}
	else if (element_nature(map[v->a][v->b]) == ROOM)
	{
		v->void_before = 0;
		v->room_before = 1;
	}
}

int	check_map_cols(char **map)
{
	t_validation_vars	v;

	init_validation_vars(&v);
	col_skip_initial_spaces(map, &v);
	while (map[0] && map[0][v.b])
	{
		if (col_empty_line_in_map(map, &v))
			continue ;
		if (col_check_empty_line_rules(map, &v))
			return (1);
		v.a = 0;
		v.void_before = 1;
		while (map[v.a][v.b] != 31 && map[v.a][v.b] != '\0')
		{
			if (col_check_problems(map, &v))
				return (1);
			col_record_cell_type(map, &v);
			(v.a)++;
		}
		if (v.room_before
			&& (map[v.a][v.b] == 31 || map[v.a][v.b] == 127))
			return (ft_err("map is not surrounded by walls. Gap below"));
		(v.b)++;
	}
	return (0);
}
