/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 03:51:15 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 03:52:00 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"

int	get_move(int a, int b)
{
	if (a < b)
		return (1);
	return (-1);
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
	int	y;
	int	x;

	y = 0;
	ft_printf("POINT VALUES:\n");
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			ft_printf("Point[%d][%d]: ", y, x);
			ft_printf("x: %d, y: %d, z: %d | ", data->point[y][x].x, \
							data->point[y][x].y, data->point[y][x].z);
			ft_printf("ix: %d, iy: %d, iz: %d\n", data->point[y][x].ix, \
							data->point[y][x].iy, data->point[y][x].iz);
			if (data->point[y][x].is_last)
				break ;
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
