/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 22:07:05 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 05:09:11 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <math.h>

static void	rotate_x(t_data *data);
static void	rotate_y(t_data *data);
static void	rotate_z(t_data *data);
static void	rotate_xyz(t_data *data, int y, int x);

void	apply_rotation(t_data *data)
{
	int	y;
	int	x;

	data->draw.rot_cx = ((data->map.x - 1) * data->draw.scale \
		* data->draw.zoom) / 2.0;
	data->draw.rot_cy = ((data->map.y - 1) * data->draw.scale \
		* data->draw.zoom) / 2.0;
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
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}

static void	rotate_xyz(t_data *data, int y, int x)
{
	data->draw.rot_tx = data->point[y][x].x;
	data->draw.rot_ty = data->point[y][x].y;
	data->draw.rot_tz = data->point[y][x].z;
	data->draw.rot_tx -= data->draw.rot_cx;
	data->draw.rot_ty -= data->draw.rot_cy;
	data->draw.rot_tz -= data->draw.rot_cz;
	rotate_x(data);
	rotate_y(data);
	rotate_z(data);
	data->draw.rot_tx += (data->draw.rot_cx);
	data->draw.rot_ty += (data->draw.rot_cy);
	data->draw.rot_tz += data->draw.rot_cz;
	data->point[y][x].x = (int)round(data->draw.rot_tx);
	data->point[y][x].y = (int)round(data->draw.rot_ty);
	data->point[y][x].z = (int)round(data->draw.rot_tz);
}

static void	rotate_x(t_data *data)
{
	data->draw.rot_ry = data->draw.rot_ty * cos(data->draw.rot_x) - \
		data->draw.rot_tz * sin(data->draw.rot_x);
	data->draw.rot_rz = data->draw.rot_ty * sin(data->draw.rot_x) + \
		data->draw.rot_tz * cos(data->draw.rot_x);
	data->draw.rot_ty = data->draw.rot_ry;
	data->draw.rot_tz = data->draw.rot_rz;
}

static void	rotate_y(t_data *data)
{
	data->draw.rot_rx = data->draw.rot_tx * cos(data->draw.rot_y) + \
		data->draw.rot_tz * sin(data->draw.rot_y);
	data->draw.rot_tz = -data->draw.rot_tx * sin(data->draw.rot_y) + \
		data->draw.rot_tz * cos(data->draw.rot_y);
	data->draw.rot_tx = data->draw.rot_rx;
}

static void	rotate_z(t_data *data)
{
	data->draw.rot_rx = data->draw.rot_tx * cos(data->draw.rot_z) - \
		data->draw.rot_ty * sin(data->draw.rot_z);
	data->draw.rot_ty = data->draw.rot_tx * sin(data->draw.rot_z) + \
		data->draw.rot_ty * cos(data->draw.rot_z);
	data->draw.rot_tx = data->draw.rot_rx;
}
