/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 19:01:18 by vlow              #+#    #+#             */
/*   Updated: 2025/01/14 01:23:20 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"

unsigned int	blend_color(unsigned int start_color, unsigned int end_color, \
						double position)
{
	unsigned char	r;
	unsigned char	g;
	unsigned char	b;
	unsigned char	a;

	r = ((start_color >> 24) & 0xFF) * (1 - position) + \
		((end_color >> 24) & 0xFF) * position;
	g = ((start_color >> 16) & 0xFF) * (1 - position) + \
		((end_color >> 16) & 0xFF) * position;
	b = ((start_color >> 8) & 0xFF) * (1 - position) + \
		((end_color >> 8) & 0xFF) * position;
	a = (start_color & 0xFF) * (1 - position) + \
		(end_color & 0xFF) * position;
	return ((r << 24) | (g << 16) | (b << 8) | a);
}

void	apply_color(t_data *data, t_point a, t_point b)
{
	unsigned int	low_color;
	unsigned int	high_color;

	low_color = LOW_COLOUR;
	high_color = HIGH_COLOUR;
	if (a.color)
		data->color.start = a.color;
	else
		data->color.start = blend_color(low_color, high_color, \
								(double)a.oz / data->draw.max_z);
	if (b.color)
		data->color.end = b.color;
	else
		data->color.end = blend_color(low_color, high_color, \
								(double)b.oz / data->draw.max_z);
}

int	get_move(int a, int b)
{
	if (a < b)
		return (1);
	return (-1);
}

static void	line_set(t_data *data, t_point a, t_point b)
{
	data->line.dist_x = ft_abs(b.ix - a.ix);
	data->line.dist_y = ft_abs(b.iy - a.iy);
	data->line.move_x = get_move(a.ix, b.ix);
	data->line.move_y = get_move(a.iy, b.iy);
	data->line.d_err = data->line.dist_x - data->line.dist_y;
	apply_color(data, a, b);
}

static void	line_loop(t_data *data, t_point *a)
{
	int	d_err2;

	d_err2 = data->line.d_err * 2;
	if (d_err2 > -data->line.dist_y)
	{
		data->line.d_err -= data->line.dist_y;
		a->ix += data->line.move_x;
	}
	if (d_err2 < data->line.dist_x)
	{
		data->line.d_err += data->line.dist_x;
		a->iy += data->line.move_y;
	}
}

void	draw_line(t_data *data, t_point a, t_point b)
{
	int		step_inc;
	int		total_step;
	double	cur_pos;

	cur_pos = 0;
	total_step = ft_max(ft_abs(b.ix - a.ix), ft_abs(b.iy - a.iy));
	step_inc = 1.0 / total_step;
	line_set(data, a, b);
	while (1)
	{
		cur_pos = fmin(total_step + step_inc, 1.0);
		data->color.cur_color = blend_color(data->color.start, \
								data->color.end, cur_pos);
		my_pixel_put(data, a.ix, a.iy, data->color.cur_color);
		if (a.ix == b.ix && a.iy == b.iy)
			break ;
		line_loop(data, &a);
	}
}
