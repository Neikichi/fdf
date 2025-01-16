/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 01:26:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 05:08:12 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

static int	get_yx(t_data *data, char *av);
static int	get_x(t_data *data, char *line);
static int	load_map(t_data *data);
static void	init_point(t_data *data);

int	map_check(t_data *data, char *av)
{
	if (!get_yx(data, av))
		return (ft_printf("Error! Fetching map x/y size\n") * 0);
	if (!load_map(data))
		return (ft_printf("Error! Initializing map\n") * 0);
	if (!load_point(data, av))
		return (ft_printf("Error! Initializing point\n") * 0);
	return (1);
}

static int	get_yx(t_data *data, char *av)
{
	int		fd;
	int		y;
	char	*line;

	fd = open(av, O_RDONLY);
	if (fd == -1)
		return (0);
	y = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line || !get_x(data, line))
		{
			if (line)
				free(line);
			break ;
		}
		y++;
		free(line);
	}
	data->map.y = y;
	close(fd);
	return (!line);
}

static int	get_x(t_data *data, char *line)
{
	int	tx;

	tx = 0;
	if (!data->map.x)
		data->map.x = ft_word_count(line, ' ');
	else
	{
		tx = ft_word_count(line, ' ');
		if (tx != data->map.x)
		{
			ft_printf("Error! Map.X size does not match\n");
			return (0);
		}
	}
	return (1);
}

static int	load_map(t_data *data)
{
	int	i;

	i = 0;
	data->point = malloc(data->map.y * sizeof(t_point *));
	if (!data->point)
		return (free_point(data) * 0);
	while (i < data->map.y)
	{
		data->point[i] = malloc(data->map.x * sizeof(t_point));
		if (!data->point[i])
			return (free_point(data) * 0);
		i++;
	}
	init_point(data);
	return (1);
}

static void	init_point(t_data *data)
{
	int	y;

	y = 0;
	while (y < data->map.y)
	{
		ft_memset(data->point[y], 0, sizeof(t_point) * data->map.x);
		y++;
	}
}
