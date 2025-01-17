/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   isometric.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 22:17:23 by vlow              #+#    #+#             */
/*   Updated: 2025/01/18 02:31:57 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <math.h>

void	apply_isometric(t_data *data)
{
	int		y;
	int		x;
	float	offset_x;

	y = 0;
	offset_x = (float)WIDTH / 4 - \
		((data->map.x - data->map.y) * cos(data->draw.angle)) / 2;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->point[y][x].ix = (data->point[y][x].x - data->point[y][x].y) \
				* cos(data->draw.angle);
			data->point[y][x].iy = (data->point[y][x].x + data->point[y][x].y) \
				* sin(data->draw.angle) - (data->point[y][x].z);
			data->point[y][x].ix += offset_x;
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
	get_imin_imax(data);
}
