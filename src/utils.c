/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 03:34:25 by vlow              #+#    #+#             */
/*   Updated: 2025/01/14 01:13:01 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <stdlib.h>
#include <limits.h>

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

void	free_split(char **str)
{
	char	**temp;

	if (!str)
		return ;
	temp = str;
	while (*temp)
	{
		free(*temp);
		temp++;
	}
	free(str);
}


void	split_print(char **str)
{
	int	i;

	i = 0;
	if (!str)
	{
		ft_printf("Split returned NULL.\n");
		return ;
	}
	ft_printf("Split result:\n");
	while (str[i])
	{
		ft_printf("[%d]: %s\n", i, str[i]);
		i++;
	}
	ft_printf("[%d]: %s\n", i, str[i]);
}

void	print_point_values(t_data *data)
{
	int y = 0;
	int x;

	ft_printf("POINT VALUES:\n");
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			// Print the original and isometric coordinates
			ft_printf("Point[%d][%d]: ", y, x);
			ft_printf("x: %d, y: %d, z: %d | ", 
					data->point[y][x].x, 
					data->point[y][x].y, 
					data->point[y][x].z);
			ft_printf("ix: %d, iy: %d, iz: %d\n", 
					data->point[y][x].ix, 
					data->point[y][x].iy, 
					data->point[y][x].iz);

			if (data->point[y][x].is_last)
				break;
			x++;
		}
		y++;
	}
}

void	print_debug_values(t_data *data)
{
	ft_printf("DEBUG VALUES:\n");
	ft_printf("Max ix: %d\n", data->draw.max_ix);
	ft_printf("Min ix: %d\n", data->draw.min_ix);
	ft_printf("Max iy: %d\n", data->draw.max_iy);
	ft_printf("Min iy: %d\n", data->draw.min_iy);
	ft_printf("Max iz: %d\n", data->draw.max_z);
	ft_printf("Min iz: %d\n", data->draw.min_z);
}

