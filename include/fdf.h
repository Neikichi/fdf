/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 17:13:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/19 13:13:06 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

// Window size
# define WIDTH 1920
# define HEIGHT 1080

//color
# define RED	0x00FF0000
# define ORANGE	0x00FFA500
# define YELLOW	0x00FFFF00
# define GREEN	0x0000FF00
# define CYAN	0x0000FFFF
# define BLUE	0x000000FF
# define PURPLE	0x00800080
# define WHITE	0x00FFFFFF
# define BLACK	0x00000000
# define GREY	0x80808080
# define M_CYAN	0x0066FFFF
# define T_GREY	0x00CCCCCC
# define N_ORGE	0x00FFA07A
# define HIGH_COLOUR	RED
# define LOW_COLOUR		BLUE
# define TEXT_COLOR		T_GREY
# define MENU_COLOR		M_CYAN
# define NB_COLOR		N_ORGE
# define P_FRONT 1
# define P_BACK 2
# define P_LEFT 3
# define P_RIGHT 4
# define P_TOP 5
# define P_BOTTOM 6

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
}	t_img;

typedef struct s_key
{
	int	alt;
	int	ctrl;
	int	shift;
}	t_key;

typedef struct s_color
{
	unsigned int	start;
	unsigned int	end;
	unsigned int	cur_color;
	unsigned int	low;
	unsigned int	high;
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
	int		min_ix;
	int		max_ix;
	int		min_iy;
	int		max_iy;
	int		parallel;
	int		p_view;
}	t_draw;

typedef struct s_map
{
	int		x;
	int		y;
	int		err;
	char	*name;
}	t_map;

typedef struct s_point
{
	int				x;
	int				y;
	int				z;
	int				ox;
	int				oy;
	int				oz;
	int				ix;
	int				iy;
	int				iz;
	unsigned int	color;
	int				is_last;
}	t_point;

typedef struct s_menu
{
	int	x;
	int	y;
	int	inc;
	int	flag;
}	t_menu;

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
	t_menu	menu;
}	t_data;

// mlx
void			init_data(t_data *data, char *av);
void			load_line(t_data *data);
void			reset_line(t_data *data);
int				close_exit(t_data *data);
void			apply_rotation(t_data *data);
void			apply_isometric(t_data *data);
void			apply_parallel(t_data *data);
void			apply_scale(t_data *data);
void			apply_shift(t_data *data);
void			apply_color(t_data *data, t_point a, t_point b);
unsigned int	blend_color(unsigned int start_color, \
						unsigned int end_color, double position);
void			my_pixel_put(t_data *data, int x, int y, int color);
void			draw_line(t_data *data, t_point a, t_point b);
int				map_check(t_data *data, char *av);
int				load_point(t_data *data, char *av);

// key hook
int				input_key(int key, t_data *data);
int				key_press(int key, t_data *data);
int				key_release(int key, t_data *data);
void			print_legend(t_data *data);
void			ctrl_key(t_data *data, int key);
void			shift_key(t_data *data, int key);
void			alt_key(t_data *data, int key);
void			parallel_key(t_data *data, int key);
void			else_key(t_data *data, int key);
void			reload_win(t_data *data);

// Menu
void			print_menu(t_data *data);
void			draw_background(t_data *data, int height, int width);
char			*menu_get_pview(int view);
char			*menu_get_color(unsigned int color);
void			low_next_color(t_data *data);
void			high_next_color(t_data *data);
void			menu_title(t_data *data, int x, int y, char *str);
void			menu_text(t_data *data, int x, int y, char *str);
void			menu_tval(t_data *data, int x, int y, char *str);
void			menu_nb(t_data *data, int x, int y, int nbr);
void			print_smenu(t_data *data);

// utils
int				ft_word_count(const char *str, char sep);
int				safe_atoi_check(const char *nptr);
int				free_split(char **str);
int				free_point(t_data *data);
int				free_mlx(t_data *data);
void			split_print(char **str);
void			get_imin_imax(t_data *data);
void			reset_imin_imax(t_data *data);
void			print_point_values(t_data *data);
void			print_debug_values(t_data *data);
int				get_move(int a, int b);

#endif
