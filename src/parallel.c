/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parallel.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 22:24:35 by vlow              #+#    #+#             */
/*   Updated: 2025/01/13 22:32:00 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"

static void	front_back(t_data *data, int y, int x);
static void	left_right(t_data *data, int y, int x);
static void	top_bottom(t_data *data, int y, int x);

void	apply_parallel(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	while (y < data->map.y)
	{
		x = 0;
		while (1)
		{
			if (data->draw.p_view == P_FRONT || data->draw.p_view == P_BACK)
				front_back(data, y, x);
			if (data->draw.p_view == P_LEFT || data->draw.p_view == P_RIGHT)
				left_right(data, y, x);
			if (data->draw.p_view == P_TOP || data->draw.p_view == P_BOTTOM)
				top_bottom(data, y, x);
			if (data->point[y][x].is_last)
				break ;
			x++;
		}
		y++;
	}
}

static void	front_back(t_data *data, int y, int x)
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
}

static void	left_right(t_data *data, int y, int x)
{
	if (data->draw.p_view == P_LEFT)
	{
		data->point[y][x].ix = data->point[y][x].y;
		data->point[y][x].iy = data->point[y][x].z;
	}
	else if (data->draw.p_view == P_RIGHT)
	{
		data->point[y][x].ix = -data->point[y][x].y + data->draw.max_y;
		data->point[y][x].iy = data->point[y][x].z;
	}
}

static void	top_bottom(t_data *data, int y, int x)
{
	if (data->draw.p_view == P_TOP)
	{
		data->point[y][x].ix = data->point[y][x].x;
		data->point[y][x].iy = data->point[y][x].y;
	}
	else if (data->draw.p_view == P_BOTTOM)
	{
		data->point[y][x].ix = data->point[y][x].x;
		data->point[y][x].iy = -data->point[y][x].y + data->draw.max_y;
	}
}
