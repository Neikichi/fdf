/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 04:35:20 by vlow              #+#    #+#             */
/*   Updated: 2025/01/18 02:33:25 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <stdlib.h>
#include <mlx.h>

void	menu_nb(t_data *data, int x, int y, int nbr)
{
	char	*str;

	str = ft_itoa(nbr);
	mlx_string_put(data->vars.mlx, data->vars.win, x, y, NB_COLOR, str);
	free(str);
}

void	menu_text(t_data *data, int x, int y, char *str)
{
	mlx_string_put(data->vars.mlx, data->vars.win, x, y, TEXT_COLOR, str);
}

void	menu_tval(t_data *data, int x, int y, char *str)
{
	mlx_string_put(data->vars.mlx, data->vars.win, x, y, NB_COLOR, str);
}

void	menu_title(t_data *data, int x, int y, char *str)
{
	mlx_string_put(data->vars.mlx, data->vars.win, x, y, MENU_COLOR, str);
}

void	print_smenu(t_data *data)
{
	data->menu.x = 20;
	data->menu.y = 20;
	data->menu.inc = 20;
	draw_background(data, 50, 130);
	menu_title(data, data->menu.x, data->menu.y += data->menu.inc, \
													"[ Map Data ]");
	menu_text(data, data->menu.x, data->menu.y - data->menu.inc, \
													"Toggle Menu :");
	menu_tval(data, data->menu.x + 85, data->menu.y - data->menu.inc, "M");
	menu_text(data, data->menu.x + 80, data->menu.y, "[+]");
}
