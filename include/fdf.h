/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 17:13:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/15 01:14:24 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

#include "libft.h"
#include "mlx.h"
#include <math.h>
# define WIDTH 1280
# define HEIGHT 720

// colors
# define RED	0x00FF0000
# define DRED	0x00660000
# define GREEN	0x0000FF00
# define BLUE	0x000000FF
# define DBLUE	0x00000066
# define PURPLE	0x00B491C8
# define WHITE	0x00FFFFFF
# define DGREEN	0x00006600
# define BLACK	0x00000000
# define GREY	0x00888888
# define DGREY	0x00333333
# define DARK_BLUE	0x000080
# define GROUND_COLOUR	GREEN
# define HIGH_COLOUR	RED
# define LOW_COLOUR		BLUE
# define ISO	0.8167
# define MARGIN	100
# define P_FRONT 1
# define P_BACK 2
# define P_LEFT 3
# define P_RIGHT 4
# define P_TOP 5
# define P_BOTTOM 6


// # define MIN(a, b) ( ((a) < (b)) * (a) + ((a) >= (b)) * (b) )
// # define MAX(a, b) ( ((a) > (b)) * (a) + ((a) <= (b)) * (b) )
// # define ABS(x) (((x) < 0) * -(x) + ((x) >= 0) * (x))



typedef struct s_vars
{
	void	*mlx;
	void	*win;
}	t_vars;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		cur_color;
}	t_img;

typedef struct s_key
{
	int	alt;
	int	ctrl;
	int	shift;
	int	parallel;
	int	p_wait;
}	t_key;

typedef struct s_color
{
	int				max_z;
	int				min_z;
	unsigned int	start;
	unsigned int	end;
	unsigned int	cur_color;
}	t_color;

typedef struct s_line
{
	int		dist_x;
	int		dist_y;
	int		dist_z;
	int		move_x;
	int		move_y;
	int		move_z;
	int		d_err;
}	t_line;

typedef struct s_draw
{
	int		min_x;
	int		max_x;
	int		min_y;
	int		max_y;
	int		min_z;
	int		max_z;
	double	zoom;
	double	scale;
	double	z_scale;
	int		shift_x;
	int		shift_y;
	int		offset_x;
	int		offset_y;
	int		isometric;
	double	angle;
	double	rot_x;
	double	rot_y;
	double	rot_z;
	double	rot_tx;
	double	rot_ty;
	double	rot_tz;
	double	rot_cx;
	double	rot_cy;
	double	rot_cz;
	double	rot_rx;
	double	rot_ry;
	double	rot_rz;
	int		color;
	int		min_ix;
	int		max_ix;
	int		min_iy;
	int		max_iy;
	int		parallel;
	int		p_view;
}	t_draw;

typedef struct s_map
{
	int	x;
	int	y;
}	t_map;

typedef struct s_point
{
	int	x;
	int	y;
	int	z;
	int	ox;
	int	oy;
	int	oz;
	int	ix;
	int	iy;
	int	iz;
	unsigned int	color;
	int	is_last;
}	t_point;

typedef struct s_data
{
	t_vars	vars;
	t_img	img;
	t_draw	draw;
	t_map	map;
	t_point	**point;
	t_key	key;
	t_color	color;
	t_line	line;
}	t_data;

void	init_data(t_data *data);
void	load_line(t_data *data);
void	reset_line(t_data *data);
int		close_exit(t_data *data);
void	apply_rotation(t_data *data);
void	apply_isometric(t_data *data);
void	apply_parallel(t_data *data);
void	apply_scale(t_data *data);
void	apply_shift(t_data *data);
void	apply_color(t_data *data, t_point a, t_point b);
unsigned int	blend_color(unsigned int start_color, unsigned int end_color, double position);
void	my_pixel_put(t_data *data, int x, int y, int color);
void	draw_line(t_data *data, t_point a, t_point b);
int		map_check(t_data *data, char *av);
int		load_point(t_data *data, char *av);



// key
int		input_key(int key, t_data *data);
int		key_press(int key, t_data *data);
int		key_release(int key, t_data *data);
void	print_legend(t_data *data);
void	ctrl_key(t_data *data, int key);
void	shift_key(t_data *data, int key);
void	alt_key(t_data *data, int key);
void	parallel_key(t_data *data, int key);
void	else_key(t_data *data, int key);
void	reload_win(t_data *data);

// utils
int		ft_word_count(const char *str, char sep);
int		safe_atoi_check(const char *nptr);
int		free_split(char **str);
int		free_point(t_data *data);
int		free_mlx(t_data *data);
void	split_print(char **str);
void	get_imin_imax(t_data *data);
void	reset_imin_imax(t_data *data);
void	print_point_values(t_data *data);
void	print_debug_values(t_data *data);
int		get_move(int a, int b);



#endif
