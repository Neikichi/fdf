/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyhook.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 04:09:14 by vlow              #+#    #+#             */
/*   Updated: 2025/01/05 04:38:37 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "X11/X.h"
#include "X11/keysym.h"
#include "mlx.h"
#include <stdlib.h>

int	input_key(int key, t_data *data)
{
	ft_printf("Key Pressed: [%d]\n", key);
	if (key == XK_Escape || key == XK_q)
	{
		mlx_destroy_window(data->vars.mlx, data->vars.win);
		exit(0);
	}

	return (0);
}

void	print_legend(t_data *data)
{
	char	*str;

	str = "up, down, left, right: move diagram";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 5, DGREEN, str);
	str = "3d/2d mode or zoom";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 20, DGREEN, str);
	str = "z-scale or rotation";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 35, DGREEN, str);
	str = "full screen mode";
	mlx_string_put(data->vars.mlx, data->vars.win, 10, 50, DGREEN, str);
}
