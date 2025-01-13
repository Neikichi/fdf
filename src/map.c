/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 01:26:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/14 01:34:50 by vlow             ###   ########.fr       */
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
		return (0);
	if (!load_map(data))
		return (0);
	if (!load_point(data, av))
		return (0);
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
			break ;
			// free(line);
			// return (0);
		}
		y++;
		free(line);
	}
	free(line);
	data->map.y = y;
	close(fd);
	return (1);
}

static int	get_x(t_data *data, char *line)
{
	int tx;
	
	tx = 0;
	if (!data->map.x)
		data->map.x = ft_word_count(line, ' ');
	else
	{
		tx = ft_word_count(line, ' ');
		if (tx != data->map.x)
			return (0);
	}
	return (1);
}

static int	load_map(t_data *data)
{
	int i;

	i = 0;
	data->point = malloc(data->map.y * sizeof(t_point *));
	if (!data->point)
	{
		// freeeeeeeeeeeeee
		return (0);
	}
	while (i < data->map.y)
	{
		data->point[i] = malloc(data->map.x * sizeof(t_point));
		if (!data->point[i])
		{
			// free all memory
			return (0);
		}
		i++;
	}
	// data->point[i] = NULL;
	init_point(data);
	return (1);
}

static void	init_point(t_data *data)
{
	int y;

	y = 0;
	while (y < data->map.y)
	{
		ft_memset(data->point[y], 0, sizeof(t_point) * data->map.x);
		y++;
	}
}
