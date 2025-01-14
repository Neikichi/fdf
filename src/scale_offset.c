/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scale_offset.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 22:33:38 by vlow              #+#    #+#             */
/*   Updated: 2025/01/14 23:48:22 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"

void	apply_scale(t_data *data)
{
	int		y;
	int		x;
	float	padding;

	padding = 0.7;
	data->draw.scale = ft_fmin(((float)WIDTH * padding) / data->map.x, \
				((float)HEIGHT * padding) / (data->map.y + data->draw.max_z));
	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->point[y][x].x = data->point[y][x].ox * \
				data->draw.scale * data->draw.zoom;
			data->point[y][x].y = data->point[y][x].oy * \
				data->draw.scale * data->draw.zoom;
			data->point[y][x].z = data->point[y][x].oz * \
				(data->draw.scale / data->draw.z_scale) * data->draw.zoom;
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}

void	apply_shift(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	data->draw.offset_x = (WIDTH - (data->map.x * data->draw.scale)) / 2;
	data->draw.offset_y = (HEIGHT - (data->map.y * data->draw.scale)) / 2;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->point[y][x].ix += data->draw.offset_x + data->draw.shift_x;
			data->point[y][x].iy += data->draw.offset_y + data->draw.shift_y;
			data->color.min_z = ft_min(data->point[y][x].iz, data->color.min_z);
			data->color.max_z = ft_max(data->point[y][x].iz, data->color.max_z);
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}
