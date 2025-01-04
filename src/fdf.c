/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 22:27:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/05 06:39:56 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <stdlib.h>
#include "X11/X.h"
#include "X11/keysym.h"
#include "mlx.h"
#include <fcntl.h>
#include <unistd.h>

void	init_data(t_data *data)
{
	ft_memset(data, 0, sizeof(t_data));
	data->draw.scale = 20;
	data->draw.z_scale = 1;
	data->draw.isometric = 0;
	data->draw.angle = 0.523599 * 2; // 0.523599
	data->draw.shift_x = WIDTH / 3;
	data->draw.shift_y = HEIGHT / 3;
}

int	get_x(t_data *data, char *line)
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

int	get_yx(t_data *data, char *av)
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

int	load_x(t_data *data, char *line, int y)
{
	char	**temp;
	int		i;

	temp = ft_split(line, ' ');
	i = 0;
	while (temp[i])
	{
		if (!safe_atoi_check(temp[i]))
			return (0);
		data->point[y][i].z = ft_atoi(temp[i]);
		data->point[y][i].y = y;
		data->point[y][i].x = i;
		i++;
	}
	data->point[y][--i].is_last = 1;
	return (1);
}

int	load_point(t_data *data, char *av)
{
	int		fd;
	char	*line;
	int		i;

	fd = open(av, O_RDONLY);
	if (fd == -1)
		return (0);
	i = 0;
	while (i < data->map.y)
	{
		line = get_next_line(fd);
		if (!line)
			return (0);
		if (!load_x(data, line, i++))
			return (0);
		free(line);
	}
	// free(line);
	close(fd);
	return (1);
}

int	load_map(t_data *data)
{
	int i;

	i = 0;
	data->point = malloc(data->map.y * sizeof(t_point *));
	if (!data->point)
	{
		// freeeeeeeeeeeeee
		return (0);
	}
	while (i < data->map.x)
	{
		data->point[i] = malloc(data->map.x * sizeof(t_point));
		if (!data->point[i])
		{
			// free all memory
			return (0);
		}
		i++;
	}
	data->point[i] = NULL;
	return (1);
}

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

void	init_mlx(t_data *data)
{
	data->vars.mlx = mlx_init();
	data->vars.win = mlx_new_window(data->vars.mlx, WIDTH, HEIGHT, "Hello FDF");
}

int main(int ac, char **av)
{
	t_data data;
	// char *av[] = {
	// 	av[0] = "fdf",
	// 	av[1] = "maps/test_maps/42.fdf"
	// };
	if (ac != 2)
	{
		ft_printf("Error! Usage: \"./fdf <path>/42.fdf\"\n");
		return (1);
	}
	init_data(&data);
	map_check(&data, av[1]);
	init_mlx(&data);
	load_line(&data);
	mlx_key_hook(data.vars.win, input_key, &data);
	mlx_loop(data.vars.mlx);


	return EXIT_SUCCESS;
}
