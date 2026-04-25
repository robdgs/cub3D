/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rd-agost <rd-agost@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 21:50:24 by rd-agost          #+#    #+#             */
/*   Updated: 2026/02/26 16:48:10 by rd-agost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

int	ft_process_line(t_scene *sc, char *line, int *in_map)
{
	if (!line || ft_str_only_whitespace(line))
		return (0);
	if (!*in_map && ft_line_is_map_row(line))
	{
		if (!ft_headers_complete(sc))
			return (ft_err("map started before all headers were parsed"));
		*in_map = 1;
	}
	if (!*in_map)
		return (ft_dispatch_header(sc, line));
	return (0);
}

int	ft_read_scene_file_loop(t_read_vars *v, int fd, char ***map, t_scene *sc)
{
	while (1)
	{
		v->line = ft_gnl(fd);
		if (!v->line)
			break ;
		ft_trim_newline(v->line);
		if (ft_process_line(sc, v->line, &v->in_map))
		{
			free(v->line);
			return (1);
		}
		if (!v->in_map)
		{
			free(v->line);
			continue ;
		}
		if ((int)ft_strlen(v->line) > *v->maxlen)
			*v->maxlen = ft_strlen(v->line);
		if (ft_append_map_line(map, v->line, v->map_rows))
			return (1);
		v->map_rows++;
		free(v->line);
	}
	return (0);
}

int	ft_add_sentinel_line(char ***map, int maxlen, int map_rows)
{
	char	*endline;
	int		i;

	endline = malloc(sizeof(char) * (maxlen + 1));
	if (!endline)
		return (ft_err("malloc failed in sentinel line"));
	i = 0;
	while (i < maxlen)
	{
		endline[i] = 31;
		i++;
	}
	endline[maxlen] = '\0';
	if (ft_append_map_line(map, endline, map_rows))
		return (free(endline), 1);
	free(endline);
	return (0);
}

int	ft_read_scene_file(t_scene *sc, int fd, int *maxlen, char ***map)
{
	t_read_vars	v;

	v.in_map = 0;
	v.map_rows = 0;
	v.maxlen = maxlen;
	if (ft_read_scene_file_loop(&v, fd, map, sc))
		return (1);
	if (ft_add_sentinel_line(map, *maxlen, v.map_rows))
		return (1);
	v.map_rows++;
	if (!v.in_map || !(*map))
		return (ft_err("no map found in scene file"));
	if (v.map_rows > 1)
		return (v.map_rows);
	return (0);
}

int	ft_parse_scene(t_game *g, const char *path)
{
	int			fd;
	char		**map__;
	int			res;
	int			row;
	int			maxlen;

	row = 0;
	maxlen = 0;
	ft_init_scene_data(&g->scene);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (ft_err("cannot open scene file"));
	map__ = NULL;
	row = ft_read_scene_file(&g->scene, fd, &maxlen, &map__);
	close(fd);
	if (row == 1)
		return (1);
	res = ft_parse_map(g, &map__, row, maxlen);
	return (res);
}
