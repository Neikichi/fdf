/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyhook.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:09:14 by vlow              #+#    #+#             */
/*   Updated: 2025/01/14 02:44:16 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "X11/X.h"
#include "X11/keysym.h"
#include "mlx.h"
#include <stdlib.h>
#include <stdio.h>

int key_press(int key, t_data *data)
{
    if (key == XK_Control_L || key == XK_Control_R)
        data->key.ctrl = 1;
    if (key == XK_Shift_L || key == XK_Shift_R)
        data->key.shift = 1;
    if (key == XK_Alt_L || key == XK_Alt_R)
		data->key.alt = 1;
	input_key(key, data);
    return (0);
}

int key_release(int key, t_data *data)
{
    if (key == XK_Control_L || key == XK_Control_R)
        data->key.ctrl = 0;
    if (key == XK_Shift_L || key == XK_Shift_R)
        data->key.shift = 0;
    if (key == XK_Alt_L || key == XK_Alt_R)
		data->key.alt = 0;
    return (0);
}

int	input_key(int key, t_data *data)
{
	// ft_printf("Key Pressed: [%d]\n", key);
	if (key == XK_Escape || key == XK_q)
		close_win(data);
	if (data->key.ctrl)
		ctrl_key(data, key);
	else if (data->key.shift)
		shift_key(data, key);
	else if (data->key.alt)
		alt_key(data, key);
	else
		else_key(data, key);
	reload_win(data);
	return (0);
}

void	print_legend(t_data *data)
{
	char	*str;

	str = "up, down, left, right: move diagram";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 5, DGREEN, str);
	str = "3d/2d mode or zoom";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 20, DGREEN, str);
	str = "z-scale or rotation";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 35, DGREEN, str);
	str = "full screen mode";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 50, DGREEN, str);
}

void	reload_win(t_data *data)
{
	ft_bzero(data->img.addr, WIDTH * HEIGHT * (data->img.bpp / 8));
	load_line(data);
	mlx_put_image_to_window(data->vars.mlx, data->vars.win, data->img.img, 0, 0);
}

int	close_win(t_data *data)
{
	mlx_destroy_window(data->vars.mlx, data->vars.win);
	mlx_destroy_image(data->vars.mlx, data->img.img);
	exit(0);
}
