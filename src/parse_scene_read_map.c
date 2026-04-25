/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_two.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 18:17:42 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/26 18:22:17 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

char	**ft_append_line(char ***matrix, char *line, int count)
{
	char	**new_matrix;
	int		i;

	new_matrix = malloc(sizeof(char *) * (count + 2));
	if (!new_matrix)
		return (NULL);
	i = 0;
	while (*matrix && i < count)
	{
		new_matrix[i] = (*matrix)[i];
		i++;
	}
	new_matrix[i] = ft_strdup(line);
	if (!new_matrix[i])
		return (NULL);
	i++;
	new_matrix[i] = NULL;
	free(*matrix);
	return (new_matrix);
}

int	ft_append_map_line(char ***map, char *line, int count)
{
	*map = ft_append_line(map, line, count);
	if (!(*map))
		return (ft_err("malloc failed in map allocation"));
	return (0);
}
