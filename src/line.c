/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:41:12 by vlow              #+#    #+#             */
/*   Updated: 2025/01/09 04:03:29 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <math.h>
#include <stdio.h>
#include <float.h>


int	ft_abs(int i)
{
	if (i < 0)
		return (-i);
	return (i);
}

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
	data->draw.isometric = 1;
	data->draw.angle = 0.523599;
	data->draw.shift_x = WIDTH / 3;
	data->draw.shift_y = HEIGHT / 3;
	data->draw.zoom = 1.0;
	data->draw.rot_x = 0.0;
	data->draw.rot_y = 0.0;
	data->draw.rot_z = 0.0;
}

void	rotate_xyz(t_data *data, int y, int x)
{
	data->draw.rot_tx = data->point[y][x].ix;
	data->draw.rot_ty = data->point[y][x].iy;
	data->draw.rot_tz = data->point[y][x].z;
	data->draw.rot_tx -= data->draw.rot_cx + data->draw.shift_x;
	data->draw.rot_ty -= data->draw.rot_cy + data->draw.shift_y;
	data->draw.rot_tz -= data->draw.rot_cz;
	data->draw.rot_ry = data->draw.rot_ty * cos(data->draw.rot_x) - \
		data->draw.rot_tz * sin(data->draw.rot_x);
	data->draw.rot_rz = data->draw.rot_ty * sin(data->draw.rot_x) + \
		data->draw.rot_tz * cos(data->draw.rot_x);
	data->draw.rot_rx = data->draw.rot_tx * cos(data->draw.rot_y) + \
		data->draw.rot_rz * sin(data->draw.rot_y);
	data->draw.rot_rz = -data->draw.rot_tx * sin(data->draw.rot_y) + \
		data->draw.rot_rz * cos(data->draw.rot_y);
	data->draw.rot_tx = data->draw.rot_rx * cos(data->draw.rot_z) - \
		data->draw.rot_ry * sin(data->draw.rot_z);
	data->draw.rot_ty = data->draw.rot_rx * sin(data->draw.rot_z) + \
		data->draw.rot_ry * cos(data->draw.rot_z);
	data->draw.rot_tx += (data->draw.rot_cx) + data->draw.shift_x;
	data->draw.rot_ty += (data->draw.rot_cy) + data->draw.shift_y;
	data->draw.rot_tz += data->draw.rot_cz;
	data->point[y][x].ix = (int)round(data->draw.rot_tx);
	data->point[y][x].iy = (int)round(data->draw.rot_ty);
	data->point[y][x].z = (int)round(data->draw.rot_tz);
}

void apply_rotation(t_data *data)
{
    int	y;
	int	x;

	data->draw.rot_cx = (data->map.x * data->draw.scale * data->draw.zoom) / 2.0;
	data->draw.rot_cy = (data->map.y * data->draw.scale * data->draw.zoom) / 2.0;
	data->draw.rot_cz = (data->draw.max_z + data->draw.min_z) / 2.0;
	// if (data->draw.isometric)
	// {
	// 	data->draw.rot_cx = ((data->draw.min_ix + data->draw.max_ix) / 2.0);
	// 	data->draw.rot_cy = ((data->draw.min_iy + data->draw.max_iy) / 2.0);
	// }
	// else
	// {
	// 	data->draw.rot_cx = ((data->draw.min_x + data->draw.max_x) / 2.0) * (data->draw.scale * data->draw.zoom);
	// 	data->draw.rot_cy = ((data->draw.min_y + data->draw.max_y) / 2.0) * (data->draw.scale * data->draw.zoom);
	// }
	// data->draw.rot_cz = (data->draw.min_z) * (data->draw.scale * data->draw.zoom) / 2.0;
	
	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			rotate_xyz(data, y, x);
			// data->point[y][x].ix = data->point[y][x].x;
			// data->point[y][x].iy = data->point[y][x].y;
			// data->point[y][x].iz = data->point[y][x].z;
			// ft_printf("ix: [%d] iy: [%d] iz: [%d]\n", data->point[y][x].ix, data->point[y][x].iy, data->point[y][x].iz);
			// ft_printf("x: [%d] y: [%d] z: [%d]\n", data->point[y][x].x, data->point[y][x].y, data->point[y][x].z);
			if (data->point[y][x].is_last)
				break ;
			x++;
        }
		y++;
    }
}

void apply_isometric_centered(t_data *data, double center_screen_x, double center_screen_y)
{
    int y, x;
    double min_ix = DBL_MAX;
    double max_ix = -DBL_MAX;
    double min_iy = DBL_MAX;
    double max_iy = -DBL_MAX;

    // 1) First pass: compute isometric coords (i_x, i_y) with *no* final shift,
    //    track the bounding box of the isometric result.
    for (y = 0; y < data->map.y; y++)
    {
        x = 0;
        while (1)
        {
            // Pre-isometric coords from your shift/scale step
            double px = data->point[y][x].x; 
            double py = data->point[y][x].y;
            double pz = data->point[y][x].z;

            // Basic isometric formula (no extra shift_x or shift_y added):
            double i_x = (px - py) * cos(data->draw.angle);
            double i_y = (px + py) * sin(data->draw.angle) - pz;  // subtract z

            // Store these temporarily (we'll adjust them in pass 2)
            data->point[y][x].ix = i_x;
            data->point[y][x].iy = i_y;

            // Track bounding box
            if (i_x < min_ix) min_ix = i_x;
            if (i_x > max_ix) max_ix = i_x;
            if (i_y < min_iy) min_iy = i_y;
            if (i_y > max_iy) max_iy = i_y;

            if (data->point[y][x].is_last)
                break;
            x++;
        }
    }

    // 2) Compute the center of that bounding box in isometric space
    double iso_center_x = (min_ix + max_ix) / 2.0;
    double iso_center_y = (min_iy + max_iy) / 2.0;

    // 3) Decide where you want that center in screen coordinates.
    //    Here we're passing in (center_screen_x, center_screen_y).
    //    The offset needed:
    double offset_x = center_screen_x - iso_center_x;
    double offset_y = center_screen_y - iso_center_y;

    // 4) Second pass: apply the offset to each isometric point
    for (y = 0; y < data->map.y; y++)
    {
        x = 0;
        while (1)
        {
            data->point[y][x].ix += offset_x;
            data->point[y][x].iy += offset_y;

            if (data->point[y][x].is_last)
                break;
            x++;
        }
    }

    // Optional: Print debug info if needed
    // printf("Iso bounding box: [%f..%f, %f..%f]\n", min_ix, max_ix, min_iy, max_iy);
    // printf("Iso center: (%f, %f)\n", iso_center_x, iso_center_y);
    // printf("Offset: (%f, %f)\n", offset_x, offset_y);
}

void apply_isometric(t_data *data)
{
    int y = 0;
    int x;

    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
			data->point[y][x].ix = (data->point[y][x].x - data->point[y][x].y) * \
				cos(data->draw.angle) + data->draw.shift_x;
			data->point[y][x].iy = (data->point[y][x].x + data->point[y][x].y) * sin(data->draw.angle) - (data->point[y][x].z);// * cos(data->draw.rot_x) * cos(data->draw.rot_y));
			// data->point[y][x].iy -= HEIGHT / 5;
			// if (data->point[y][x].z)
			// {
			// 	ft_printf("ix: [%d] iy: [%d] iz: [%d]\n", data->point[y][x].ix, data->point[y][x].iy, data->point[y][x].iz);
			// 	ft_printf("x: [%d] y: [%d] z: [%d]\n", data->point[y][x].x, data->point[y][x].y, data->point[y][x].z);
			// }
			data->draw.min_ix = MIN(data->draw.min_ix, data->point[y][x].ix);
			data->draw.max_iy = MAX(data->draw.max_ix, data->point[y][x].ix);
			data->draw.min_iy = MIN(data->draw.min_iy, data->point[y][x].iy);
			data->draw.max_iy = MIN(data->draw.max_iy, data->point[y][x].iy);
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
			data->point[y][x].x = (int)(data->point[y][x].ox * data->draw.scale * \
				data->draw.zoom) + data->draw.shift_x;
            data->point[y][x].y = (int)(data->point[y][x].oy * data->draw.scale * \
				data->draw.zoom) + data->draw.shift_y;
            data->point[y][x].z = (int)(data->point[y][x].oz * data->draw.scale * \
				data->draw.zoom);
			data->point[y][x].ix = data->point[y][x].x;
			data->point[y][x].iy = data->point[y][x].y;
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

void	apply_color(t_data *data, t_point a, t_point b)
{
	if (a.z != b.z)
	{
		data->draw.color = DRED;
	}
	else if (a.z || b.z)
	{
		data->draw.color = RED;
	}
	else
	{
		data->draw.color = BLUE;
	}
}

int	get_move(int a, int b)
{
	if (a < b)
		return (1);
	return (-1);
}

void	draw_line(t_data *data, t_point a, t_point b)
{
	int	d_err2;

	data->draw.dist_x = ABS(b.ix - a.ix);
	data->draw.dist_y = ABS(b.iy - a.iy);
	data->draw.move_x = get_move(a.ix, b.ix);
	data->draw.move_y = get_move(a.iy, b.iy);
	data->draw.d_err = data->draw.dist_x - data->draw.dist_y;
	apply_color(data, a, b);
	while (1)
	{
		my_pixel_put(data, a.ix, a.iy, data->draw.color);
		if (a.ix == b.ix && a.iy == b.iy)
			break ;
		d_err2 = data->draw.d_err * 2;
		if (d_err2 > -data->draw.dist_y)
		{
			data->draw.d_err -= data->draw.dist_y;
			a.ix += data->draw.move_x;
		}
		if (d_err2 < data->draw.dist_x)
		{
			data->draw.d_err += data->draw.dist_x;
			a.iy += data->draw.move_y;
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
	// apply_isometric_centered(data, WIDTH / 2.0, HEIGHT / 2.0);
	if (data->draw.isometric)
		apply_isometric(data);
	apply_rotation(data);
	// apply_advanced_isometric(data);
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
			else
				break ;
			x++;
		}
		y++;
	}
}
