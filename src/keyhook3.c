/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyhook3.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 02:32:24 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 15:05:42 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <X11/X.h>
#include <X11/keysym.h>

static void	else_key_h(t_data *data, int key);

void	else_key(t_data *data, int key)
{
	if (key == XK_Up)
		data->draw.shift_y -= 20;
	if (key == XK_Down)
		data->draw.shift_y += 20;
	if (key == XK_Left)
		data->draw.shift_x -= 20;
	if (key == XK_Right)
		data->draw.shift_x += 20;
	if (key == XK_r || key == XK_R)
		reset_line(data);
	if (key == XK_m || key == XK_M)
	{
		if (data->menu.flag)
			data->menu.flag = 0;
		else
			data->menu.flag = 1;
	}
	if (key == XK_w || key == XK_W)
		low_next_color(data);
	if (key == XK_e || key == XK_E)
		high_next_color(data);
	else_key_h(data, key);
}

static void	else_key_h(t_data *data, int key)
{
	if (key == XK_i || key == XK_I)
	{
		if (data->draw.isometric)
			data->draw.isometric = 0;
		else
			data->draw.isometric = 1;
	}
	if (key == XK_p || key == XK_P)
	{
		if (data->draw.parallel)
			data->draw.parallel = 0;
		else
		{
			data->draw.parallel = 1;
			data->draw.p_view = P_FRONT;
		}
	}
	if (data->draw.parallel)
		parallel_key(data, key);
}
