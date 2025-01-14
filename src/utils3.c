/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 14:49:54 by vlow              #+#    #+#             */
/*   Updated: 2025/01/15 01:11:59 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <stdlib.h>

int	free_point(t_data *data)
{
	int	y;

	if (!data->point)
		return (0);
	y = 0;
	while (y < data->map.y)
	{
		if (data->point[y])
		{
			free(data->point[y]);
			data->point[y] = NULL;
		}
		y++;
	}
	free(data->point);
	data->point = NULL;
	return (1);
}

int	free_split(char **str)
{
	char	**temp;

	if (!str)
		return (0);
	temp = str;
	while (*temp)
	{
		free(*temp);
		temp++;
	}
	free(str);
	return (1);
}

int	free_mlx(t_data *data)
{
	if (data->img.img)
	{
		mlx_destroy_image(data->vars.mlx, data->img.img);
		data->img.img = NULL;
	}
	if (data->vars.win)
	{
		mlx_destroy_window(data->vars.mlx, data->vars.win);
		data->vars.win = NULL;
	}
	if (data->vars.mlx)
	{
		mlx_destroy_display(data->vars.mlx);
		free(data->vars.mlx);
		data->vars.mlx = NULL;
	}
	return (1);
}
