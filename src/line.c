/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:41:12 by vlow              #+#    #+#             */
/*   Updated: 2025/01/06 04:30:37 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <math.h>

float	ft_max(float a, float b)
{
	if (a > b)
		return (a);
	return (b);
}

int	ft_abs(int i)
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

// void	draw_line(t_data *data, t_point a, t_point b)
// {
// 	float	sx;
// 	float	sy;
// 	float	maxs;
// 	int		color;
//
// 	set_param(data, &a, &b);
// 	sx = b.x - a.x;
// 	sy = b.y - a.y;
// 	maxs = ft_max(fmodule(sx), fmodule(sy));
// 	sx /= maxs;
// 	sy /= maxs;
// 	color = (b.z || a.z) ? RED : BLUE;
// 	color = (b.z != a.z) ? DRED : color;
// 	int ss = (int)maxs;
// 	while (ss--)
// 	// while ((int)(a.x - b.x) || (int)(a.y - b.y))
// 	{
// 		mlx_pixel_put(data->vars.mlx, data->vars.win, a.x, a.y, color);
// 		a.x += sx;
// 		a.y += sy;
// 		if (a.x > WIDTH || a.y > HEIGHT || a.y < 0 || a.x < 0)
// 			break ;
// 	}
// }

void apply_scaling(t_data *data)
{
    int y = 0;
    int x;

    while (y < data->map.y)
    {
        x = 0;
        while (1)
		{
            data->point[y][x].x *= data->draw.scale;
            data->point[y][x].y *= data->draw.scale;
            data->point[y][x].z *= data->draw.scale;
			if (data->point[y][x].is_last)
				break ;
            x++;
        }
        y++;
    }
}

void apply_transformations(t_data *data)
{
    int y = 0;
    int x;

    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
            data->point[y][x].x = (data->point[y][x].ox * data->draw.scale) + data->draw.shift_x;
            data->point[y][x].y = (data->point[y][x].oy * data->draw.scale) + data->draw.shift_y;
			if (data->point[y][x].is_last)
				break ;
            x++;
        }
        y++;
    }
}

void my_pixel_put(t_data *data, int x, int y, int color)
{
    char *dst;

    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        dst = data->img.addr + (y * data->img.line_len + x * (data->img.bpp / 8));
        *(unsigned int *)dst = color;
    }
}

void	draw_line(t_data *data, t_point a, t_point b)
{
	int dx = ft_abs(b.x - a.x);
	int dy = ft_abs(b.y - a.y);
	int sx = (a.x < b.x) ? 1 : -1;
	int sy = (a.y < b.y) ? 1 : -1;
	int err = dx - dy;
	int e2;

	int color = (b.z || a.z) ? RED : BLUE;
	color = (b.z != a.z) ? DRED : color;

	while (1)
	{
		my_pixel_put(data, a.x, a.y, color);
		if (a.x == b.x && a.y == b.y)
			break;
		e2 = err * 2;
		if (e2 > -dy)
		{
			err -= dy;
			a.x += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			a.y += sy;
		}
	}
}

void	load_line(t_data *data)
{
	int	y;
	int	x;

	// print_legend(data);
	apply_scaling(data);
	apply_transformations(data);
	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			if (y + 1 < data->map.y)
				draw_line(data, data->point[y][x], data->point[y + 1][x]);
			if (!data->point[y][x].is_last)
				draw_line(data, data->point[y][x], data->point[y][x + 1]);
			else //(data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}
