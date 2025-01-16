/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 01:32:42 by vlow              #+#    #+#             */
/*   Updated: 2025/01/15 17:26:28 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

static int	load_x(t_data *data, char *line, int y);
static int	load_color(char *str);
static void	load_min_max(t_data *data, t_point b);

int	load_point(t_data *data, char *av)
{
	int		fd;
	char	*line;
	int		y;

	fd = open(av, O_RDONLY);
	if (fd == -1)
		return (0);
	y = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line || !load_x(data, line, y))
		{
			if (line)
				free(line);
			break ;
		}
		y++;
		free(line);
	}
	close(fd);
	return (!line);
}

static int	load_x(t_data *data, char *line, int y)
{
	char	**temp;
	int		i;

	temp = ft_split(line, ' ');
	i = 0;
	while (temp[i])
	{
		if (ft_strchr(temp[i], ','))
			data->point[y][i].color = load_color(temp[i]);
		if (!safe_atoi_check(temp[i]))
			return (free_split(temp) * ft_printf("Error! Invalid z\n") * 0);
		data->point[y][i].z = ft_atoi(temp[i]);
		data->point[y][i].y = y;
		data->point[y][i].x = i;
		data->point[y][i].oz = ft_atoi(temp[i]);
		data->point[y][i].oy = y;
		data->point[y][i].ox = i;
		load_min_max(data, data->point[y][i]);
		i++;
	}
	data->point[y][--i].is_last = 1;
	free_split(temp);
	return (1);
}

static int	load_color(char *str)
{
	char	**temp;
	int		ret;

	temp = ft_split(str, ',');
	if (!temp)
		return (0);
	ret = ft_atoi_base(temp[1], 16);
	free_split(temp);
	return (ret);
}

static void	load_min_max(t_data *data, t_point b)
{
	data->draw.min_x = ft_min(data->draw.min_x, b.ox);
	data->draw.max_x = ft_max(data->draw.max_x, b.ox);
	data->draw.min_y = ft_min(data->draw.min_y, b.oy);
	data->draw.max_y = ft_max(data->draw.max_y, b.oy);
	data->draw.min_z = ft_min(data->draw.min_z, b.oz);
	data->draw.max_z = ft_max(data->draw.max_z, b.oz);
}
