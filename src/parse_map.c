/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 21:50:31 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/26 18:17:26 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

// static void	print_char_debug(char c)
// {
// 	if (c == '\0')
// 		printf("␀");
// 	else if (c == ' ')
// 		printf("·");
// 	else if (c == '\t')
// 		printf(".");
// 	else if (c == '\r')
// 		printf("\\r");
// 	else if (c == 127)
// 		printf("7");
// 	else if (c == 31)
// 		printf("8");	
// 	else
// 		printf("%c", c);
// }

// void	print_map_debug(char **map)
// {
// 	int i = 0;
// 	int j;

// 	printf("\n===== MAP DEBUG =====\n");

// 	while (map[i])
// 	{
// 		j = 0;
// 		printf("%2d | ", i);
// 		while (map[i][j])
// 		{
// 			print_char_debug(map[i][j]);
// 			j++;
// 		}
// 		printf(" ␀\n");
// 		i++;
// 	}

// 	printf("===\n\n");
// }

int	ft_validate_map(t_game *g)
{
	if (check_map_rows(g->scene.grid))
		return (1);
	if (check_map_cols(g->scene.grid))
		return (1);
	if (check_start_position(g->scene.grid))
		return (1);
	return (0);
}

static int	ft_build_grid(t_scene *sc, char ***map, int rws, int mx_cls)
{
	sc->grid_rows = rws;
	sc->grid_cols = mx_cls;
	sc->grid = ft_pad_grid(map, rws, mx_cls);
	free(*map);
	if (!sc->grid)
		return (ft_err("malloc failed building padded grid"));
	return (0);
}

int	ft_parse_map(t_game *g, char ***map, int rows, int maxlen)
{
	t_scene		*sc;

	sc = &g->scene;
	if (rows == 0)
		return (ft_err("empty map"));
	if (maxlen == 0)
		return (ft_err("map has no content"));
	if (ft_build_grid(sc, map, rows, maxlen))
		return (1);
	return (ft_validate_map(g));
}
