/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyhook2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 01:51:55 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 05:07:43 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <X11/X.h>
#include <X11/keysym.h>
#include <math.h>

void	ctrl_key(t_data *data, int key)
{
	if (key == XK_Up && data->key.ctrl)
	{
		data->draw.rot_x += M_PI / 180.0 * 2.0;
	}
	if (key == XK_Down && data->key.ctrl)
	{
		data->draw.rot_x -= M_PI / 180.0 * 2.0;
	}
	if (key == XK_Left && data->key.ctrl)
	{
		data->draw.rot_y -= M_PI / 180.0 * 2.0;
	}
	if (key == XK_Right && data->key.ctrl)
	{
		data->draw.rot_y += M_PI / 180.0 * 2.0;
	}
	if ((key == XK_plus || key == XK_equal) && data->key.ctrl)
	{
		data->draw.zoom *= 1.1;
	}
	else if (key == XK_minus && data->key.ctrl)
	{
		data->draw.zoom /= 1.1;
	}
}

void	shift_key(t_data *data, int key)
{
	if (key == XK_Left && data->key.shift)
	{
		data->draw.rot_z += M_PI / 180.0 * 2.0;
	}
	if (key == XK_Right && data->key.shift)
	{
		data->draw.rot_z -= M_PI / 180.0 * 2.0;
	}
	if (key == XK_Up && data->key.shift)
	{
		data->draw.z_scale /= 1.1;
	}
	if (key == XK_Down && data->key.shift)
	{
		data->draw.z_scale *= 1.1;
	}
}

void	alt_key(t_data *data, int key)
{
	if (key == XK_Left && data->key.alt)
	{
	}
	if (key == XK_Right && data->key.alt)
	{
	}
	if (key == XK_Up && data->key.alt)
	{
	}
	if (key == XK_Down && data->key.alt)
	{
	}
}

void	parallel_key(t_data *data, int key)
{
	if (key == XK_1 && data->draw.parallel)
	{
		data->draw.p_view = P_FRONT;
	}
	else if (key == XK_2 && data->draw.parallel)
	{
		data->draw.p_view = P_BACK;
	}
	else if (key == XK_3 && data->draw.parallel)
	{
		data->draw.p_view = P_LEFT;
	}
	else if (key == XK_4 && data->draw.parallel)
	{
		data->draw.p_view = P_RIGHT;
	}
	else if (key == XK_5 && data->draw.parallel)
	{
		data->draw.p_view = P_TOP;
	}
	else if (key == XK_6 && data->draw.parallel)
	{
		data->draw.p_view = P_BOTTOM;
	}
}
