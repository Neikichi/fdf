/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:41:12 by vlow              #+#    #+#             */
/*   Updated: 2025/01/12 14:02:20 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <float.h>
#include <limits.h>

int	ft_abs(int i)
{
	if (i < 0)
		return (-i);
	return (i);
}

void	reset_minmax(t_data *data)
{
	// data->draw.min_x = INT_MAX;
	// data->draw.max_x = INT_MIN;
	// data->draw.min_y = INT_MAX;
	// data->draw.max_y = INT_MIN;
	// data->draw.min_z = INT_MAX;
	// data->draw.max_z = INT_MIN;
	data->draw.min_ix = INT_MAX;
	data->draw.max_ix = INT_MIN;
	data->draw.min_iy = INT_MAX;
	data->draw.max_iy = INT_MIN;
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
	// data->draw.scale = 20;
	data->draw.z_scale = 1.0;
	data->draw.isometric = 1;
	data->draw.angle = 30 * M_PI / 180.0;
	data->draw.shift_x = 0;
	data->draw.shift_y = 0;
	data->draw.zoom = 1.0;
	data->draw.rot_x = 0.0;
	data->draw.rot_y = 0.0;
	data->draw.rot_z = 0.0;
}

void	rotate_xyz(t_data *data, int y, int x)
{
	data->draw.rot_tx = data->point[y][x].x;
	data->draw.rot_ty = data->point[y][x].y;
	data->draw.rot_tz = data->point[y][x].z;
	data->draw.rot_tx -= data->draw.rot_cx;// + data->draw.shift_x;
	data->draw.rot_ty -= data->draw.rot_cy;// + data->draw.shift_y;
	data->draw.rot_tz -= data->draw.rot_cz;
	data->draw.rot_ry = data->draw.rot_ty * cos(data->draw.rot_x) - \
		data->draw.rot_tz * sin(data->draw.rot_x);
	data->draw.rot_rz = data->draw.rot_ty * sin(data->draw.rot_x) + \
		data->draw.rot_tz * cos(data->draw.rot_x);
	data->draw.rot_ty = data->draw.rot_ry;
	data->draw.rot_tz = data->draw.rot_rz;
	
	data->draw.rot_rx = data->draw.rot_tx * cos(data->draw.rot_y) + \
		data->draw.rot_tz * sin(data->draw.rot_y);
	data->draw.rot_tz = -data->draw.rot_tx * sin(data->draw.rot_y) + \
		data->draw.rot_tz * cos(data->draw.rot_y);
	data->draw.rot_tx = data->draw.rot_rx;
	
	data->draw.rot_rx = data->draw.rot_tx * cos(data->draw.rot_z) - \
		data->draw.rot_ty * sin(data->draw.rot_z);
	data->draw.rot_ty = data->draw.rot_tx * sin(data->draw.rot_z) + \
		data->draw.rot_ty * cos(data->draw.rot_z);
	data->draw.rot_tx = data->draw.rot_rx;


	data->draw.rot_tx += (data->draw.rot_cx);// + data->draw.shift_x;
	data->draw.rot_ty += (data->draw.rot_cy);// + data->draw.shift_y;
	data->draw.rot_tz += data->draw.rot_cz;
	data->point[y][x].x = (int)round(data->draw.rot_tx);
	data->point[y][x].y = (int)round(data->draw.rot_ty);
	data->point[y][x].z = (int)round(data->draw.rot_tz);
}

void apply_rotation(t_data *data)
{
    int	y;
	int	x;

	data->draw.rot_cx = ((data->map.x - 1) * data->draw.scale * data->draw.zoom) / 2.0;
	data->draw.rot_cy = ((data->map.y - 1) * data->draw.scale * data->draw.zoom) / 2.0;
	data->draw.rot_cz = (data->draw.max_z + data->draw.min_z) / 2.0;
	
	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			rotate_xyz(data, y, x);
			data->point[y][x].ix = data->point[y][x].x;
			data->point[y][x].iy = data->point[y][x].y;
			data->point[y][x].iz = data->point[y][x].z;
			// ft_printf("ix: [%d] iy: [%d] iz: [%d]\n", data->point[y][x].ix, data->point[y][x].iy, data->point[y][x].iz);
			// ft_printf("x: [%d] y: [%d] z: [%d]\n", data->point[y][x].x, data->point[y][x].y, data->point[y][x].z);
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

    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
			data->point[y][x].ix = (data->point[y][x].x - data->point[y][x].y) * cos(data->draw.angle);
            data->point[y][x].iy = (data->point[y][x].x + data->point[y][x].y) * sin(data->draw.angle) - data->point[y][x].z;
            if (data->point[y][x].is_last)
                break;
            x++;
        }
        y++;
    }
}

void	get_imin_imax(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->draw.min_x = MIN(data->point[y][x].x, data->draw.min_x);
			data->draw.max_x = MAX(data->point[y][x].x, data->draw.max_x);
			data->draw.min_y = MIN(data->point[y][x].y, data->draw.min_y);
			data->draw.max_y = MAX(data->point[y][x].y, data->draw.max_y);
			data->draw.min_ix = MIN(data->point[y][x].ix, data->draw.min_ix);
			data->draw.max_ix = MAX(data->point[y][x].ix, data->draw.max_ix);
			data->draw.min_iy = MIN(data->point[y][x].iy, data->draw.min_iy);
			data->draw.max_iy = MAX(data->point[y][x].iy, data->draw.max_iy);
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}

void apply_parallel(t_data *data)
{
    int	y;
	int	x;

	y = 0;
	get_imin_imax(data);
    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
            if (data->draw.p_view == P_FRONT)
            {
                data->point[y][x].ix = data->point[y][x].x;
                data->point[y][x].iy = data->point[y][x].z;
            }
            else if (data->draw.p_view == P_BACK)
            {
                data->point[y][x].ix = -data->point[y][x].x + data->draw.max_x;
                data->point[y][x].iy = data->point[y][x].z;
            }
            else if (data->draw.p_view == P_LEFT)
            {
                data->point[y][x].ix = data->point[y][x].y;
                data->point[y][x].iy = data->point[y][x].z;
            }
            else if (data->draw.p_view == P_RIGHT)
            {
                data->point[y][x].ix = -data->point[y][x].y + data->draw.max_y;
                data->point[y][x].iy = data->point[y][x].z;
            }
            else if (data->draw.p_view == P_TOP)
            {
                data->point[y][x].ix = data->point[y][x].x;
                data->point[y][x].iy = data->point[y][x].y;
            }
            else if (data->draw.p_view == P_BOTTOM)
            {
                data->point[y][x].ix = data->point[y][x].x;
                data->point[y][x].iy = -data->point[y][x].y + data->draw.max_y;
            }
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
	// int cell_width = WIDTH / data->map.x;
	// int cell_height = HEIGHT / data->map.y;
	// int cell = MIN(cell_width, cell_height);
	// Calculate the offsets
	// if (data->draw.isometric)
	// {
	//         // Calculate effective isometric dimensions
	//        float iso_width = (data->map.x + data->map.y) * 0.1 * data->draw.scale; // cos(30°)
	//        float iso_height = (data->map.x + data->map.y) * 0.5 * data->draw.scale;  // sin(30°)
	//
	//        // Include depth (z) for height
	//        iso_height += data->color.max_z * data->draw.z_scale;
	//
	//        // Center the isometric map
	//        data->draw.offset_x = (WIDTH - iso_width) / 2;
	//        data->draw.offset_y = (HEIGHT - iso_height) / 2;
	// }
	// else
	// {
	data->draw.offset_x = (WIDTH - (data->map.x * data->draw.scale)) / 2;
	data->draw.offset_y = (HEIGHT - (data->map.y * data->draw.scale)) / 2;
	// }

    while (y < data->map.y)
    {
        x = 0;
        while (1)
        {
			data->point[y][x].ix += data->draw.offset_x + data->draw.shift_x;
			data->point[y][x].iy += data->draw.offset_y + data->draw.shift_y;
			data->color.min_z = MIN(data->point[y][x].iz, data->color.min_z);
			data->color.max_z = MAX(data->point[y][x].iz, data->color.max_z);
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

unsigned int blend_color(unsigned int start_color, unsigned int end_color, double position) {
    unsigned char r = ((start_color >> 24) & 0xFF) * (1 - position) +
                      ((end_color >> 24) & 0xFF) * position;
    unsigned char g = ((start_color >> 16) & 0xFF) * (1 - position) +
                      ((end_color >> 16) & 0xFF) * position;
    unsigned char b = ((start_color >> 8) & 0xFF) * (1 - position) +
                      ((end_color >> 8) & 0xFF) * position;
    unsigned char a = (start_color & 0xFF) * (1 - position) +
                      (end_color & 0xFF) * position;

    return (r << 24) | (g << 16) | (b << 8) | a;
}

void apply_color(t_data *data, t_point a, t_point b, unsigned int *start_color, unsigned int *end_color)
{
    // if (a.oz != b.oz)
    // {
    //     data->draw.color = DRED;
    // }
    // else if (a.oz || b.oz)
    // {
    //     data->draw.color = RED;
    // }
    // else
    // {
    //     data->draw.color = BLUE;
    // }
	unsigned int low_color = 0x0000FF; // Blue (low elevation)
    unsigned int high_color = 0xFF0000; // Red (high elevation)

    // Determine start and end colors based on elevations
    *start_color = blend_color(low_color, high_color, (double)a.oz / data->draw.max_z);
    *end_color = blend_color(low_color, high_color, (double)b.oz / data->draw.max_z);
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
    double progress;  // Progress ratio for gradient calculation
    int total_steps = MAX(ABS(b.ix - a.ix), ABS(b.iy - a.iy)); // Total number of steps
    int step = 0; // Current step along the line
	unsigned int start_color, end_color;
	
	data->draw.dist_x = ABS(b.ix - a.ix);
	data->draw.dist_y = ABS(b.iy - a.iy);
	data->draw.move_x = get_move(a.ix, b.ix);
	data->draw.move_y = get_move(a.iy, b.iy);
	data->draw.d_err = data->draw.dist_x - data->draw.dist_y;
	apply_color(data, a, b, &start_color, &end_color);
	while (1)
	{
		// my_pixel_put(data, a.ix, a.iy, data->draw.color);
        progress = total_steps ? (double)step / total_steps : 0; // Avoid division by zero
        unsigned int gradient_color = blend_color(start_color, end_color, progress);
        my_pixel_put(data, a.ix, a.iy, gradient_color); // Draw pixel with gradient color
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
		step++;
	}
}

void	apply_scale(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	float scale_factor_x;
    float scale_factor_y;

    // Calculate the scaling factors based on screen and map dimensions
    scale_factor_x = (0.5 * (float)WIDTH / (data->map.x));// ((data->draw.max_z + data->draw.min_z) / 3);
    scale_factor_y = (0.5 * (float)HEIGHT / (data->map.y));// ((data->draw.max_z + data->draw.min_z) / 3);

    // Use the smaller factor to maintain proportionality
    data->draw.scale = MIN(scale_factor_x, scale_factor_y);

	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->point[y][x].x = data->point[y][x].ox * data->draw.scale * data->draw.zoom;
			data->point[y][x].y = data->point[y][x].oy * data->draw.scale * data->draw.zoom;
			data->point[y][x].z = data->point[y][x].oz * data->draw.scale * data->draw.zoom * data->draw.z_scale;

			            // Center the map
            // data->point[y][x].x -= (data->map.x * scale_factor) / 2;
            // data->point[y][x].y -= (data->map.y * scale_factor) / 2;
			// data->point[y][x].x *= data->draw.zoom;
			// data->point[y][x].y *= data->draw.zoom;
			// data->point[y][x].z *= data->draw.zoom;
			//
			// data->point[y][x].x -= (data->map.x * data->draw.zoom) / 2;
			// data->point[y][x].y -= (data->map.y * data->draw.zoom) / 2;

			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}

void	load_line(t_data *data)
{
	int	y;
	int	x;

	// print_legend(data);
	// apply_scale(data);
	// apply_isometric_centered(data, WIDTH / 2.0, HEIGHT / 2.0);
	apply_scale(data);
	// apply_rotation(data);
	apply_rotation(data);
	if (data->draw.isometric)
		apply_isometric(data);
	if (data->draw.parallel)
		apply_parallel(data);
	apply_shift(data);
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
