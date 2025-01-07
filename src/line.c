/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:41:12 by vlow              #+#    #+#             */
/*   Updated: 2025/01/07 08:17:53 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <math.h>
#include <stdio.h>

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
	// zoom(data, a, b);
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

void	reset_line(t_data *data)
{
	int y;
	int x;

	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->point[y][x].x = data->point[y][x].ox;
			data->point[y][x].y = data->point[y][x].oy;
			data->point[y][x].z = data->point[y][x].oz;
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
	data->draw.scale = 20;
	data->draw.z_scale = 1;
	data->draw.isometric = 0;
	data->draw.angle = 0.523599;
	data->draw.shift_x = WIDTH / 3;
	data->draw.shift_y = HEIGHT / 3;
	data->draw.zoom = 1.0;
	data->draw.rot_x = 0.0;
	data->draw.rot_y = 0.0;
	data->draw.rot_z = 0.0;
}

int calculate_color(int z, int z_max)
{
    double ratio = (double)z / (double)z_max;
    int red = (int)(255 * ratio);
    int blue = (int)(255 * (1 - ratio));
    return (red << 16 | blue);
}

void apply_rotation(t_data *data)
{
    int y, x;

    // Calculate the center of the map for proper rotation
    double center_x = (data->map.x * data->draw.scale * data->draw.zoom) / 2.0;
    double center_y = (data->map.x * data->draw.scale * data->draw.zoom) / 2.0;
    double center_z = (10 + 0) / 2.0; // Assuming flat map initially (can be updated for 3D maps)

	// Calculate the center of the grid's middle section (section 5)
    // double grid_center_x = WIDTH / 3.0 * 1.5;
    // double grid_center_y = HEIGHT / 3.0 * 1.5;
	
	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
            // Temporary variables for original coordinates
            double tmp_x = data->point[y][x].x;
            double tmp_y = data->point[y][x].y;
            double tmp_z = data->point[y][x].z;

            // Translate the point to the origin
            tmp_x -= center_x;
            tmp_y -= center_y;
            tmp_z -= center_z;

            // Rotate around X-axis
            double rotated_y = tmp_y * cos(data->draw.rot_x) - tmp_z * sin(data->draw.rot_x);
            double rotated_z = tmp_y * sin(data->draw.rot_x) + tmp_z * cos(data->draw.rot_x);

            // Rotate around Y-axis
            double rotated_x = tmp_x * cos(data->draw.rot_y) + rotated_z * sin(data->draw.rot_y);
            rotated_z = -tmp_x * sin(data->draw.rot_y) + rotated_z * cos(data->draw.rot_y);

            // Rotate around Z-axis
            tmp_x = rotated_x * cos(data->draw.rot_z) - rotated_y * sin(data->draw.rot_z);
            tmp_y = rotated_x * sin(data->draw.rot_z) + rotated_y * cos(data->draw.rot_z);

            // Translate the point back to its original position
			tmp_x += (center_x) + data->draw.shift_x;
			tmp_y += (center_y) + data->draw.shift_y;
            tmp_z += center_z;

            // Update the point with the final rotated coordinates
            data->point[y][x].x = (int)round(tmp_x);
            data->point[y][x].y = (int)round(tmp_y);
            data->point[y][x].z = (int)round(tmp_z);
			printf("Point[%d][%d]: x=%d, y=%d, z=%d\n", y, x, data->point[y][x].x, data->point[y][x].y, data->point[y][x].z);

			if (data->point[y][x].is_last)
				break ;
			x++;
        }
		y++;
    }
}

void apply_isometric(t_data *data)
{
    int y = 0;
    int x;
    double angle = M_PI / 6;  // 30 degrees for isometric projection

    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
            // Apply isometric projection to compute screen coordinates
            data->point[y][x].ix = (data->point[y][x].x - data->point[y][x].y) * cos(angle) + data->draw.shift_x;
            data->point[y][x].iy = (data->point[y][x].x + data->point[y][x].y) * sin(angle) - data->point[y][x].z;
			// data->point[y][x].ix += data->draw.shift_x;
			data->point[y][x].iy -= HEIGHT / 5;

            if (data->point[y][x].is_last)
                break;
            x++;
        }
        y++;
    }
}

void apply_shift(t_data *data)
{
    int y = 0;
    int x;

    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
			data->point[y][x].x = (int)(data->point[y][x].ox * data->draw.scale * data->draw.zoom) + data->draw.shift_x;
            data->point[y][x].y = (int)(data->point[y][x].oy * data->draw.scale * data->draw.zoom) + data->draw.shift_y;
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
	int dx = ft_abs(b.ix - a.ix);
	int dy = ft_abs(b.iy - a.iy);
	int sx = (a.ix < b.ix) ? 1 : -1;
	int sy = (a.iy < b.iy) ? 1 : -1;
	int err = dx - dy;
	int e2;

	// int color = calculate_color(a.z, 10);
	int color;
	if (a.z != b.z)
		color = DRED; // Different z values
	else if (a.z || b.z)
		color = RED;  // a.iy non-zero z value
	else
		color = BLUE; // Zero z value for both

	while (1)
	{
		my_pixel_put(data, a.ix, a.iy, color);
		if (a.ix == b.ix && a.iy == b.iy)
			break;
		e2 = err * 2;
		if (e2 > -dy)
		{
			err -= dy;
			a.ix += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			a.iy += sy;
		}
	}
}

void	load_line(t_data *data)
{
	int	y;
	int	x;

	// print_legend(data);
	// apply_scale(data);
	apply_shift(data);
	apply_rotation(data);
	apply_isometric(data);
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
