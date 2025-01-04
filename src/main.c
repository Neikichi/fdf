/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 17:25:50 by vlow              #+#    #+#             */
/*   Updated: 2025/01/02 21:28:17 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "fdf.h"
#include "mlx.h"
#include <stdlib.h>
#include <X11/keysym.h>
#include <X11/X.h>
#include <math.h>

// int	close(int key, t_env *vars)
// {
// 	if (key == XK_Escape)
// 	{
// 		mlx_destroy_window(vars->mlx, vars->win);
// 	}
// 	return (0);
// }
//
// // int	key_input(int key, t_img *mlx)
// // {
// // 	(void)mlx;
// // 	ft_printf("Hello KeyPress: [%d]\n", key);
// // 	return (0);
// // }
//
// // void change_color(t_img *img)
// // {
// //     static int color_phase = 0;
// //
// //     if (color_phase < 256)
// //         img->cur_color = (color_phase << 16); // Red to yellow
// //     else if (color_phase < 512)
// //         img->cur_color = ((511 - color_phase) << 16) | ((color_phase - 256) << 8); // Yellow to green
// //     else if (color_phase < 768)
// //         img->cur_color = ((color_phase - 512) << 8); // Green to cyan
// //     else if (color_phase < 1024)
// //         img->cur_color = ((1023 - color_phase) << 8) | (color_phase - 768); // Cyan to blue
// //     else if (color_phase < 1280)
// //         img->cur_color = ((color_phase - 1024) << 16) | (255 - (color_phase - 1024)); // Blue to magenta
// //     else
// //         img->cur_color = ((1535 - color_phase) << 16); // Magenta to red
// //
// //     color_phase = (color_phase + 1) % 1536;
// // }
//
// void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
// {
// 	char	*dst;
//
//     if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
// 		return ;
//
// 	dst = img->addr + (y * img->llen + x * (img->bpp / 8));
// 	// ft_printf("dst: %p, x: %d, y: %d, bpp: %d, llen: %d\n", dst, x, y, img->bpp, img->llen);
// 	*(unsigned int*)dst = color;
// }
//
//
// void project_point(int x, int y, int z, int *px, int *py) {
//     float scale = 20.0;  // Use a floating-point value for scaling
//     float iso_angle = 0.523599; // ~30 degrees in radians
//
//     // Cast integers to float for proper floating-point arithmetic
//     *px = (int)((x - y) * cos(iso_angle) * scale + (float)WIDTH / 2);
//     *py = (int)((x + y) * sin(iso_angle) * scale - z * scale / 2 + (float)HEIGHT / 2);
// }
//
//
// void draw_line(t_img *img, int x0, int y0, int x1, int y1, int color) {
//     int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
//     int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
//     int err = dx + dy, e2;
//
//     while (1) {
//         my_mlx_pixel_put(img, x0, y0, color); // Plot the point
//         if (x0 == x1 && y0 == y1) break;     // Reached the endpoint
//         e2 = 2 * err;
//         if (e2 >= dy) { err += dy; x0 += sx; }
//         if (e2 <= dx) { err += dx; y0 += sy; }
//     }
// }
//
// void render_wireframe(t_img *img, int **map, int rows, int cols) {
//     int x, y, px1, py1, px2, py2;
//
//     for (y = 0; y < rows; y++) {
//         for (x = 0; x < cols; x++) {
//             // Project the current point
//             project_point(x, y, map[y][x], &px1, &py1);
//
//             // Connect to the right neighbor
//             if (x + 1 < cols) {
//                 project_point(x + 1, y, map[y][x + 1], &px2, &py2);
//                 draw_line(img, px1, py1, px2, py2, 0xFFFFFF); // Example color
//             }
//
//             // Connect to the bottom neighbor
//             if (y + 1 < rows) {
//                 project_point(x, y + 1, map[y + 1][x], &px2, &py2);
//                 draw_line(img, px1, py1, px2, py2, 0xFFFFFF); // Example color
//             }
//         }
//     }
// }
//
// // void render_screen(t_img *img)
// // {
// //     int x, y;
// //
// //     for (y = 0; y < HEIGHT; y++) {
// //         for (x = 0; x < WIDTH; x++) {
// // 			// ft_printf("x: %d, y: %d\n", x, y);
// //             my_mlx_pixel_put(img, x, y, img->cur_color);
// //         }
// //     }
// // }
//
// // int render_next_frame(t_data *data)
// // {
// //     change_color(&data->img);   // Update the current color
// //     render_screen(&data->img);  // Draw the screen with the current color
// // 	// ft_printf("mlx: %p, win: %p, img: %p, addr: %p\n", data->vars.mlx, data->vars.win, data->img.img, data->img.addr);
// //     mlx_put_image_to_window(data->vars.mlx, data->vars.win, data->img.img, 0, 0); // Display the image
// // 	// ft_printf("here\n");
// //     return (0);
// // }
//
//
// // int main(void)
// // {
// // 	// void	*mlx;
// // 	// void	*mlx_win;
// // 	t_data	data;
// // 	// t_vars	vars;
// // 	// t_img	img;
// //
// // 	data.vars.mlx = mlx_init();
// // 	if (!data.vars.mlx)
// // 		return (1);
// // 	data.vars.win = mlx_new_window(data.vars.mlx, WIDTH, HEIGHT, "Hello World!");
// // 	if (!data.vars.win)
// // 	{
// // 		mlx_destroy_display(data.vars.mlx);
// // 		free(data.vars.mlx);
// // 		return (1);
// // 	}
// // 	data.img.img = mlx_new_image(data.vars.mlx, WIDTH, HEIGHT);
// // 	data.img.addr = mlx_get_data_addr(data.img.img, &data.img.bpp, &data.img.llen, &data.img.endian);
// // 	// ft_printf("mlx: %p, win: %p, img: %p, addr: %p\n", data.vars.mlx, data.vars.win, data.img.img, data.img.addr);
// // 	data.img.cur_color = 0;
// // 	// mlx_pixel_put(&mlx.mlx, &mlx.win, 5, 5, 0x00FF0000);
// // 	my_mlx_pixel_put(&data.img, 5, 5, 0x00FF0000);
// // 	mlx_put_image_to_window(data.vars.mlx, data.vars.win, data.img.img, 0, 0);
// // 	// mlx_key_hook(data.vars.win, key_input, &data.vars.mlx);
// // 	// mlx_mouse_hook(data.vars.win, key_input, &data.vars.mlx);
// // 	mlx_loop_hook(data.vars.mlx, render_next_frame, &data);
// // 	mlx_hook(data.vars.win, KeyPress, KeyPressMask, close, &data.vars);
// // 	mlx_loop(data.vars.mlx);
// //
// //
// // 	mlx_destroy_window(data.vars.mlx, data.vars.win);
// // 	mlx_destroy_display(data.vars.mlx);
// // 	return (0);
// // }
//
// int main() {
//     t_env env;
//
//     // Step 1: Create a temporary map
// 	int temp_map[10][10] = {
// 		{0, 1, 2, 3, 4, 5, 4, 3, 2, 1},
// 		{1, 2, 3, 4, 5, 6, 5, 4, 3, 2},
// 		{2, 3, 4, 5, 6, 7, 6, 5, 4, 3},
// 		{3, 4, 5, 6, 7, 8, 7, 6, 5, 4},
// 		{4, 5, 6, 7, 8, 9, 8, 7, 6, 5},
// 		{5, 6, 7, 8, 9, 10, 9, 8, 7, 6},
// 		{4, 5, 6, 7, 8, 9, 8, 7, 6, 5},
// 		{3, 4, 5, 6, 7, 8, 7, 6, 5, 4},
// 		{2, 3, 4, 5, 6, 7, 6, 5, 4, 3},
// 		{1, 2, 3, 4, 5, 6, 5, 4, 3, 2}
// 	};
//
//     // Convert the 2D array into a dynamic array for compatibility
//     env.rows = 4;
//     env.cols = 4;
//     env.map = malloc(env.rows * sizeof(int *));
//     for (int i = 0; i < env.rows; i++) {
//         env.map[i] = malloc(env.cols * sizeof(int));
//         for (int j = 0; j < env.cols; j++) {
//             env.map[i][j] = temp_map[i][j];
//         }
//     }
//
//     // Step 2: Initialize MiniLibX
//     env.mlx = mlx_init();
//     env.win = mlx_new_window(env.mlx, WIDTH, HEIGHT, "FdF");
//     env.img.img = mlx_new_image(env.mlx, WIDTH, HEIGHT);
//     env.img.addr = mlx_get_data_addr(env.img.img, &env.img.bpp, &env.img.llen, &env.img.endian);
//
//     // Step 3: Render the wireframe
//     render_wireframe(&env.img, env.map, env.rows, env.cols);
//
//     // Step 4: Display the image in the window
//     mlx_put_image_to_window(env.mlx, env.win, env.img.img, 0, 0);
//
// 	// mlx_hook(env.mlx, KeyPress, KeyPressMask, close, &env);
//     // Step 5: Set up event handling and enter loop
//     mlx_loop(env.mlx);
//
//     // Free memory (optional cleanup step)
//     for (int i = 0; i < env.rows; i++)
//         free(env.map[i]);
//     free(env.map);
//
//     return 0;
// }
