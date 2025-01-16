/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 03:56:38 by vlow              #+#    #+#             */
/*   Updated: 2025/01/16 15:29:41 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include <fcntl.h>

static void	menu_data(t_data *data);
static void	menu_data_h(t_data *data);
static void	menu_controls(t_data *data);
static void	menu_controls_h(t_data *data);

void	print_menu(t_data *data)
{
	data->menu.x = 20;
	data->menu.y = 20;
	data->menu.inc = 20;
	draw_background(data, HEIGHT, 256);
	menu_title(data, data->menu.x, data->menu.y += data->menu.inc, \
													"[ Map Data ]");
	menu_text(data, data->menu.x, data->menu.y - data->menu.inc, \
													"Toggle Menu :");
	menu_tval(data, data->menu.x + 85, data->menu.y - data->menu.inc, "M");
	menu_tval(data, data->menu.x + 80, data->menu.y, "[-]");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Name :");
	if (!data->map.name)
		menu_tval(data, data->menu.x + 40, data->menu.y, "Invalid Name");
	else
		menu_tval(data, data->menu.x + 40, data->menu.y, data->map.name);
	menu_data(data);
	data->menu.y += data->menu.inc;
	menu_title(data, data->menu.x, data->menu.y += data->menu.inc, \
													"[ Controls  ]");
	menu_controls(data);
}

static void	menu_data(t_data *data)
{
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Width : ");
	menu_nb(data, data->menu.x + 50, data->menu.y, WIDTH);
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Height : ");
	menu_nb(data, data->menu.x + 60, data->menu.y, HEIGHT);
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
				"X, Y, Z : [      ]  [      ] [      ]");
	menu_nb(data, data->menu.x + 70, data->menu.y, \
							data->point[data->map.y / 2][data->map.x / 2].ix);
	menu_nb(data, data->menu.x + 130, data->menu.y, \
							data->point[data->map.y / 2][data->map.x / 2].iy);
	menu_nb(data, data->menu.x + 190, data->menu.y, \
							data->point[data->map.y / 2][data->map.x / 2].iz);
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Zoom : ");
	menu_nb(data, data->menu.x + 45, data->menu.y, \
									(int)((data->draw.zoom - 1) * 100 + 0.5));
	menu_tval(data, data->menu.x + 70, data->menu.y, "%");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
													"Z Elevation :");
	menu_nb(data, data->menu.x + 85, data->menu.y, \
								(int)((data->draw.z_scale - 1) * 100 + 0.5));
	menu_tval(data, data->menu.x + 110, data->menu.y, "%");
	menu_data_h(data);
}

static void	menu_data_h(t_data *data)
{
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
										"Isometric / Parallel :    /");
	menu_nb(data, data->menu.x + 140, data->menu.y, data->draw.isometric);
	menu_nb(data, data->menu.x + 170, data->menu.y, data->draw.parallel);
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
													"Low Color :");
	menu_tval(data, data->menu.x + 90, data->menu.y, \
									menu_get_color(data->color.low));
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
													"High Color :");
	menu_tval(data, data->menu.x + 90, data->menu.y, \
									menu_get_color(data->color.high));
}

static void	menu_controls(t_data *data)
{
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Move :");
	menu_tval(data, data->menu.x + 50, data->menu.y, "Arrow Key");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
													"Rotate X/Y :");
	menu_tval(data, data->menu.x + 80, data->menu.y, "Ctrl + Arrow Key");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
														"Rotate Z :");
	menu_tval(data, data->menu.x + 70, data->menu.y, \
											"Shift + Arrow Left/Right");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
														"Z Elevation :");
	menu_tval(data, data->menu.x + 90, data->menu.y, \
												"Shift + Arrow Up/Down");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
														"Zoom In/Out :");
	menu_tval(data, data->menu.x + 90, data->menu.y, "Ctrl + -/+");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
													"Toggle Isometric :");
	menu_tval(data, data->menu.x + 115, data->menu.y, "I");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
													"Toggle Parallel :");
	menu_tval(data, data->menu.x + 107, data->menu.y, "P");
	menu_controls_h(data);
}

static void	menu_controls_h(t_data *data)
{
	if (data->draw.parallel)
	{
		menu_tval(data, data->menu.x + 120, data->menu.y, "[-]");
		menu_title(data, data->menu.x + 20, data->menu.y += data->menu.inc, \
														"[ Current View :");
		menu_tval(data, data->menu.x + 125, data->menu.y, \
										menu_get_pview(data->draw.p_view));
		menu_title(data, data->menu.x + 165, data->menu.y, "]");
		menu_tval(data, data->menu.x + 20, data->menu.y += data->menu.inc, \
												"1: Front, 2: Back, 3: Left");
		menu_tval(data, data->menu.x + 20, data->menu.y += data->menu.inc, \
												"4: Right, 5: Top, 6: Bottom");
	}
	else
		menu_text(data, data->menu.x + 120, data->menu.y, "[+]");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
														"Switch Low Color :");
	menu_tval(data, data->menu.x + 118, data->menu.y, "W");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, \
														"Switch High Color :");
	menu_tval(data, data->menu.x + 122, data->menu.y, "E");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Reset :");
	menu_tval(data, data->menu.x + 50, data->menu.y, "R");
	menu_text(data, data->menu.x, data->menu.y += data->menu.inc, "Exit :");
	menu_tval(data, data->menu.x + 50, data->menu.y, "ESC / Q");
}
