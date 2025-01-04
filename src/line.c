/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:41:12 by vlow              #+#    #+#             */
/*   Updated: 2025/01/05 05:38:13 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <math.h>

float	max(float a, float b)
{
	if (a > b)
		return (a);
	return (b);
}

float	fmodule(float i)
{
	if (i < 0)
		return (-i);
	return (i);
}

void	isometric(t_point *data, double angle)
{
	data->x = (data->x - data->y) * cos(angle);
	data->y = (data->x - data->y) * sin(angle) - data->z;
}

void	zoom(t_data *data, t_point *a, t_point *b)
{
	a->x *= data->draw.scale;
	a->y *= data->draw.scale;
	b->x *= data->draw.scale;
	b->y *= data->draw.scale;
	a->x *= data->draw.scale;
	a->z *= data->draw.z_scale;
	b->z *= data->draw.z_scale;
}

void	set_param(t_data *data, t_point *a, t_point *b)
{
	zoom(data, a, b);
	if (data->draw.isometric)
	{
		isometric(a, data->draw.angle);
		isometric(b, data->draw.angle);
	}
	a->x += data->draw.shift_x;
	a->y += data->draw.shift_y;
	b->x += data->draw.shift_x;
	b->y += data->draw.shift_y;
}

void	draw_line(t_data *data, t_point a, t_point b)
{
	float	sx;
	float	sy;
	float	maxs;
	int		color;

	set_param(data, &a, &b);
	sx = b.x - a.x;
	sy = b.y - a.y;
	maxs = max(fmodule(sx), fmodule(sy));
	sx /= maxs;
	sy /= maxs;
	color = (b.z || a.z) ? RED : BLUE;
	color = (b.z != a.z) ? DRED : color;
	while ((int)(a.x - b.x) || (int)(a.y - b.y))
	{
		mlx_pixel_put(data->vars.mlx, data->vars.win, a.x, a.y, color);
		a.x += sx;
		a.y += sy;
		if (a.x > WIDTH || a.y > HEIGHT || a.y < 0 || a.x < 0)
			break ;
	}
}

void	load_line(t_data *data)
{
	int	y;
	int	x;

	print_legend(data);
	y = 0;
	while (data->point[y])
	{
		x = 0;
		while (1)
		{
			if (data->point[y + 1])
				draw_line(data, data->point[y][x], data->point[y + 1][x]);
			if (!data->point[y][x].is_last)
				draw_line(data, data->point[y][x], data->point[y][x + 1]);
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}
