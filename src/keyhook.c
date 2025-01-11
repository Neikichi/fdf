/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyhook.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:09:14 by vlow              #+#    #+#             */
/*   Updated: 2025/01/11 20:23:53 by vlow             ###   ########.fr       */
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
	if (key == XK_p || key == XK_P)
	{
		data->key.parallel = 1;
		data->key.p_wait = 1;
	}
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
	if (key == XK_p || key == XK_P)
	{
		data->key.parallel = 0;
		if (data->key.p_wait && data->draw.parallel)
			data->draw.parallel = 0;
		else if (data->key.p_wait && !data->draw.parallel)
		{
			data->draw.parallel = 1;
			data->draw.p_view = P_FRONT;
		}
	}
	// input_key(key, data);
    return (0);
}

double	twopi(double angle)
{
	int pi2;

	pi2 = 2 * M_PI;
	while (angle >= pi2)
		angle -= pi2;
	while (angle < 0)
		angle += pi2;
	return (angle);
}

int	input_key(int key, t_data *data)
{
	// ft_printf("Key Pressed: [%d]\n", key);
	if (key == XK_Escape || key == XK_q)
	{
		close_win(data);
	}
	if (data->key.ctrl)
	{
		if (key == XK_Up && data->key.ctrl)
		{
			data->draw.rot_x += M_PI / 180.0 * 2.0;
			// data->draw.rot_x = twopi(data->draw.rot_x);
		}
		if (key == XK_Down && data->key.ctrl)
		{
			data->draw.rot_x -= M_PI / 180.0 * 2.0;
			// ft_printf("rot_x--\n");
			// data->draw.rot_x = twopi(data->draw.rot_x);
		}
		if (key == XK_Left && data->key.ctrl)
		{
			data->draw.rot_y += M_PI / 180.0 * 2.0;
			// data->draw.rot_y = twopi(data->draw.rot_y);
			// printf("rot_y updated: %f\n", data->draw.rot_x);
		}
		if (key == XK_Right && data->key.ctrl)
		{
			data->draw.rot_y -= M_PI / 180.0 * 2.0;
			// data->draw.rot_y = twopi(data->draw.rot_y);
			// printf("rot_y updated: %f\n", data->draw.rot_x);
		}
		if ((key == XK_plus || key == XK_equal) && data->key.ctrl)
		{
			data->draw.zoom *= 1.1;
		}
		else if (key == XK_minus && data->key.ctrl)
		{
			data->draw.zoom /= 1.1;
		}

	}
	else if (data->key.shift)
	{
		if (key == XK_Left && data->key.shift)
		{
			data->draw.rot_z += M_PI / 180.0 * 2.0;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
		if (key == XK_Right && data->key.shift)
		{
			data->draw.rot_z -= M_PI / 180.0 * 2.0;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
		if (key == XK_Up && data->key.shift)
		{
			data->draw.angle += M_PI / 180.0 * 2.0;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
		if (key == XK_Down && data->key.shift)
		{
			data->draw.angle -= M_PI / 180.0 * 2.0;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
	}
	else if (data->key.alt)
	{
		if (key == XK_Left && data->key.alt)
		{
			// data->draw.rot_z += M_PI / 180.0 * 2.0;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
		if (key == XK_Right && data->key.alt)
		{
			// data->draw.rot_z -= M_PI / 180.0 * 2.0;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
		if (key == XK_Up && data->key.alt)
		{
			data->draw.z_scale *= 1.1;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
		if (key == XK_Down && data->key.alt)
		{
			data->draw.z_scale /= 1.1;
			// data->draw.rot_z = twopi(data->draw.rot_z);
		}
	}
	else if (data->key.parallel && data->draw.parallel)
	{
		if (key == XK_1 && data->draw.parallel)
		{
			data->draw.p_view = P_FRONT;
			data->key.p_wait = 0;
			ft_printf("xk1\n");
		}
		if (key == XK_2 && data->draw.parallel)
		{
			data->draw.p_view = P_BACK;
			data->key.p_wait = 0;
			ft_printf("xk2\n");
		}
		if (key == XK_3 && data->draw.parallel)
		{
			data->draw.p_view = P_LEFT;
			data->key.p_wait = 0;
			ft_printf("xk3\n");
		}
		if (key == XK_4 && data->draw.parallel)
		{
			data->draw.p_view = P_RIGHT;
			data->key.p_wait = 0;
			ft_printf("xk4\n");
		}
		if (key == XK_5 && data->draw.parallel)
		{
			data->draw.p_view = P_TOP;
			data->key.p_wait = 0;
			ft_printf("xk5\n");
		}
		if (key == XK_6 && data->draw.parallel)
		{
			data->draw.p_view = P_BOTTOM;
			data->key.p_wait = 0;
			ft_printf("xk6\n");
		}
	}
	else
	{
		if (key == XK_Up)
		{
			data->draw.shift_y -= 20;
		}
		if (key == XK_Down)
		{
			data->draw.shift_y += 20;
			ft_printf("shift_y: [%d]\n", data->point[data->map.y - 1][data->map.x - 1].iy);
		}
		if (key == XK_Left)
		{
			data->draw.shift_x -= 20;
		}
		if (key == XK_Right)
		{
			data->draw.shift_x += 20;
		}
		if (key == XK_r || key == XK_R)
		{
			reset_line(data);
		}
		if (key == XK_i || key == XK_I)
		{
			if (data->draw.isometric)
				data->draw.isometric = 0;
			else
				data->draw.isometric = 1;
		}
		// if (key == XK_p || key == XK_P)
		// {
		// }
		
	}
	// mlx_clear_window(data->vars.mlx, data->vars.win);
	// mlx_destroy_image(data->vars.mlx, data->img.img);
	// data->img.img = mlx_new_image(data->vars.mlx, WIDTH, HEIGHT);
	ft_bzero(data->img.addr, WIDTH * HEIGHT * (data->img.bpp / 8));
	load_line(data);
	mlx_put_image_to_window(data->vars.mlx, data->vars.win, data->img.img, 0, 0);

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

int	close_win(t_data *data)
{
	mlx_destroy_window(data->vars.mlx, data->vars.win);
	mlx_destroy_image(data->vars.mlx, data->img.img);
	exit(0);
}
