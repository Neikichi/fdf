/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 03:34:25 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 05:09:40 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <math.h>
#include <limits.h>

static void	reset_line_val(t_data *data);

void	reset_line(t_data *data)
{
	int	y;
	int	x;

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
	reset_line_val(data);
}

static void	reset_line_val(t_data *data)
{
	data->draw.z_scale = 1.0;
	data->draw.isometric = 1;
	data->draw.parallel = 0;
	data->draw.angle = 30 * M_PI / 180.0;
	data->draw.shift_x = 0;
	data->draw.shift_y = 0;
	data->draw.zoom = 1.0;
	data->draw.rot_x = 0.0;
	data->draw.rot_y = 0.0;
	data->draw.rot_z = 0.0;
	data->color.low = BLUE;
	data->color.high = RED;
}

void	reset_imin_imax(t_data *data)
{
	data->draw.min_x = INT_MAX;
	data->draw.max_x = INT_MIN;
	data->draw.min_y = INT_MAX;
	data->draw.max_y = INT_MIN;
	data->draw.min_ix = INT_MAX;
	data->draw.max_ix = INT_MIN;
	data->draw.min_iy = INT_MAX;
	data->draw.max_iy = INT_MIN;
}

void	get_imin_imax(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	reset_imin_imax(data);
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			data->draw.min_x = ft_min(data->point[y][x].x, data->draw.min_x);
			data->draw.max_x = ft_max(data->point[y][x].x, data->draw.max_x);
			data->draw.min_y = ft_min(data->point[y][x].y, data->draw.min_y);
			data->draw.max_y = ft_max(data->point[y][x].y, data->draw.max_y);
			data->draw.min_ix = ft_min(data->point[y][x].ix, data->draw.min_ix);
			data->draw.max_ix = ft_max(data->point[y][x].ix, data->draw.max_ix);
			data->draw.min_iy = ft_min(data->point[y][x].iy, data->draw.min_iy);
			data->draw.max_iy = ft_max(data->point[y][x].iy, data->draw.max_iy);
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}

int	safe_atoi_check(const char *nptr)
{
	int			neg;
	long int	amt;

	amt = 0;
	neg = 0;
	while (ft_isspace(*nptr))
	{
		nptr++;
	}
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			neg = 1;
		nptr++;
	}
	while (ft_isdigit(*nptr))
	{
		amt = amt * 10 + (*nptr - '0');
		if ((!neg && (amt > INT_MAX)) || (neg && (-amt < INT_MIN)))
			return (0);
		nptr++;
	}
	return (1);
}
