/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 22:27:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 15:36:21 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include "X11/X.h"
#include "X11/keysym.h"
#include "mlx.h"
#include <fcntl.h>
#include <unistd.h>
#include <math.h>
#include <limits.h>

void	init_data(t_data *data, char *av)
{
	ft_memset(data, 0, sizeof(t_data));
	data->draw.scale = 2.0;
	data->draw.z_scale = 1.0;
	data->draw.isometric = 1;
	data->draw.angle = M_PI / 6;
	data->draw.zoom = 1.0;
	data->draw.p_view = 1;
	data->color.low = BLUE;
	data->color.high = RED;
	if (ft_strchr(av, '/'))
		data->map.name = ft_strdup(ft_strrchr(av, '/') + 1);
	else
		data->map.name = ft_strdup(av);
}

void	init_mlx(t_data *data)
{
	data->vars.mlx = mlx_init();
	if (!data->vars.mlx)
	{
		ft_printf("Error! Failed to initialize MLX\n");
		close_exit(data);
	}
	data->vars.win = mlx_new_window(data->vars.mlx, WIDTH, HEIGHT, "Hello FDF");
	if (!data->vars.win)
	{
		ft_printf("Error! Failed to initialize WIN\n");
		close_exit(data);
	}
	data->img.img = mlx_new_image(data->vars.mlx, WIDTH, HEIGHT);
	if (!data->img.img)
	{
		ft_printf("Error! Failed to initialize IMG\n");
		close_exit(data);
	}
	data->img.addr = mlx_get_data_addr(data->img.img, &data->img.bpp, \
									&data->img.line_len, &data->img.endian);
	if (!data->img.addr)
	{
		ft_printf("Error! Failed to initialize IMG Addr\n");
		close_exit(data);
	}
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 2)
	{
		ft_printf("Error! Usage: \"./fdf <path>/42.fdf\"\n");
		exit(1);
	}
	init_data(&data, av[1]);
	if (!map_check(&data, av[1]))
	{
		ft_printf("Error! Invalid Map\n");
		close_exit(&data);
	}
	init_mlx(&data);
	mlx_put_image_to_window(data.vars.mlx, data.vars.win, data.img.img, 0, 0);
	reload_win(&data);
	mlx_hook(data.vars.win, KeyPress, KeyPressMask, key_press, &data);
	mlx_hook(data.vars.win, KeyRelease, KeyReleaseMask, key_release, &data);
	mlx_hook(data.vars.win, DestroyNotify, 0, close_exit, &data);
	mlx_loop(data.vars.mlx);
	close_exit(&data);
	return (0);
}
