/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu3.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 03:58:24 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 15:22:48 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"

void	draw_background(t_data *data, int height, int width)
{
	int	y;
	int	x;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			my_pixel_put(data, x, y, 0x151515);
			x++;
		}
		y++;
	}
}

void	low_next_color(t_data *data)
{
	const unsigned int	colors[9] = {RED, ORANGE, YELLOW, \
					GREEN, CYAN, BLUE, PURPLE, WHITE, GREY};
	const int			num_color = 9;
	int					i;

	i = 0;
	while (i < num_color)
	{
		if (data->color.low == colors[i])
		{
			data->color.low = colors[(i + 1) % num_color];
			return ;
		}
		i++;
	}
	data->color.low = colors[0];
}

void	high_next_color(t_data *data)
{
	const unsigned int	colors[9] = {RED, ORANGE, YELLOW, \
					GREEN, CYAN, BLUE, PURPLE, WHITE, GREY};
	const int			num_color = 9;
	int					i;

	i = 0;
	while (i < num_color)
	{
		if (data->color.high == colors[i])
		{
			data->color.high = colors[(i + 1) % num_color];
			return ;
		}
		i++;
	}
	data->color.high = colors[0];
}

char	*menu_get_color(unsigned int color)
{
	if (color == RED)
		return ("RED");
	if (color == ORANGE)
		return ("ORANGE");
	if (color == YELLOW)
		return ("YELLOW");
	if (color == GREEN)
		return ("GREEN");
	if (color == CYAN)
		return ("CYAN");
	if (color == BLUE)
		return ("BLUE");
	if (color == PURPLE)
		return ("PURPLE");
	if (color == WHITE)
		return ("WHITE");
	if (color == GREY)
		return ("GREY");
	return ("DEFAULT");
}

char	*menu_get_pview(int view)
{
	if (view == P_FRONT)
		return ("Front");
	if (view == P_BACK)
		return ("Back");
	if (view == P_LEFT)
		return ("Left");
	if (view == P_RIGHT)
		return ("Right");
	if (view == P_TOP)
		return ("Top");
	if (view == P_BOTTOM)
		return ("Bottom");
	return ("DEFAULT");
}
