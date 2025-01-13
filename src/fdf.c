/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 22:27:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/12 14:04:08 by vlow             ###   ########.fr       */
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
#include <math.h>
#include <limits.h>

void	init_data(t_data *data)
{
	ft_memset(data, 0, sizeof(t_data));
	data->draw.scale = 2.0;
	data->draw.z_scale = 1.0;
	data->draw.isometric = 1;
	data->draw.angle = M_PI / 6; // 0.523599
	// data->draw.offset_x = (WIDTH);
	// data->draw.offset_y = (HEIGHT);
	// data->draw.shift_x = WIDTH / 3;
	// data->draw.shift_y = HEIGHT / 3;
	data->draw.zoom = 1.0;
	data->draw.p_view = 1;
	// data->draw.min_iz = INT_MAX;
	// data->draw.max_iz = INT_MIN;
	// data->draw.rot_x = M_PI / 4;
	// data->draw.rot_y = M_PI / 2;
	// data->draw.rot_z = 0.0;
}

void	init_point(t_data *data)
{
	int y;

	y = 0;
	while (y < data->map.y)
	{

		ft_memset(data->point[y], 0, sizeof(t_point) * data->map.x);
		y++;
	}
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

void	load_min_max(t_data *data, t_point b)
{
	data->draw.min_x = MIN(data->draw.min_x, b.ox);	
	data->draw.max_x = MAX(data->draw.max_x, b.ox);	
	data->draw.min_y = MIN(data->draw.min_y, b.oy);	
	data->draw.max_y = MAX(data->draw.max_y, b.oy);	
	data->draw.min_z = MIN(data->draw.min_z, b.oz);	
	data->draw.max_z = MAX(data->draw.max_z, b.oz);	
}

// int	load_color(t_data *data, char *str)
// {
// 	int i;
//
// 	i = 0;
//
//
// }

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
		data->point[y][i].oz = ft_atoi(temp[i]);
		data->point[y][i].oy = y;
		data->point[y][i].ox = i;
		load_min_max(data, data->point[y][i]);
		// ft_printf("Point[%d][%d]: x=%d, y=%d, z=%d, is_last=%d\n",
		// 	   y, i, data->point[y][i].x, data->point[y][i].y,
		// 	   data->point[y][i].z, data->point[y][i].is_last);
		i++;
	}
	data->point[y][--i].is_last = 1;

	// ft_printf("Point[%d][%d]: x=%d, y=%d, z=%d, is_last=%d\n",
	// 	   y, i, data->point[y][i].x, data->point[y][i].y,
	// 	   data->point[y][i].z, data->point[y][i].is_last);
	// free temp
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
	data->img.img = mlx_new_image(data->vars.mlx, WIDTH, HEIGHT);
	// if fail
	data->img.addr = mlx_get_data_addr(data->img.img, &data->img.bpp, &data->img.line_len, &data->img.endian);
	// if fail
}

int main(void)
// int main(int ac, char **av)
{
	t_data data;
	char *av[] = {
		av[0] = "fdf",
		av[1] = "maps/test_maps/42.fdf"
	};
	// if (ac != 2)
	// {
	// 	ft_printf("Error! Usage: \"./fdf <path>/42.fdf\"\n");
	// 	return (1);
	// }
	init_data(&data);
	map_check(&data, av[1]);
	init_mlx(&data);
	load_line(&data);
	mlx_put_image_to_window(data.vars.mlx, data.vars.win, data.img.img, 0, 0);
	print_legend(&data);
	// mlx_key_hook(data.vars.win, input_key, &data);
	mlx_hook(data.vars.win, KeyPress, KeyPressMask, key_press, &data);
	mlx_hook(data.vars.win, KeyRelease, KeyReleaseMask, key_release, &data);
	mlx_hook(data.vars.win, DestroyNotify, 0, close_win, &data);
	mlx_loop(data.vars.mlx);


	return EXIT_SUCCESS;
}
