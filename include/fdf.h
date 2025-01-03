/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vlow <vlow@student.42kl.edu.my>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/02 17:13:46 by vlow              #+#    #+#             */
/*   Updated: 2025/01/03 13:40:26 by vlow             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

#include "libft.h"
#include "mlx.h"
# define WIDTH 1280
# define HEIGHT 720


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
	int		llen;
	int		endian;
	int		cur_color;
}	t_img;

typedef struct s_env {
    void    *mlx;     // MiniLibX instance
    void    *win;     // Window pointer
    t_img   img;      // Image buffer
    int     **map;    // 2D array for map heights
    int     rows;     // Number of rows in the map
    int     cols;     // Number of columns in the map
    int     zoom;     // Zoom level for rendering
    float   angle_x;  // Rotation angle for x-axis
    float   angle_y;  // Rotation angle for y-axis
    float   angle_z;  // Rotation angle for z-axis
    int     offset_x; // Horizontal offset (panning)
    int     offset_y; // Vertical offset (panning)
    int     base_color; // Base color for rendering
} t_env;

typedef struct s_data
{
	t_vars	vars;
	t_img	img;
}	t_data;

// typedef enum {
//     KeyPress = 2,
//     KeyRelease = 3,
//     ButtonPress = 4,
//     ButtonRelease = 5,
//     MotionNotify = 6,
//     EnterNotify = 7,
//     LeaveNotify = 8,
//     FocusIn = 9,
//     FocusOut = 10,
//     KeymapNotify = 11,
//     Expose = 12,
//     GraphicsExpose = 13,
//     NoExpose = 14,
//     VisibilityNotify = 15,
//     CreateNotify = 16,
//     DestroyNotify = 17,
//     UnmapNotify = 18,
//     MapNotify = 19,
//     MapRequest = 20,
//     ReparentNotify = 21,
//     ConfigureNotify = 22,
//     ConfigureRequest = 23,
//     GravityNotify = 24,
//     ResizeRequest = 25,
//     CirculateNotify = 26,
//     CirculateRequest = 27,
//     PropertyNotify = 28,
//     SelectionClear = 29,
//     SelectionRequest = 30,
//     SelectionNotify = 31,
//     ColormapNotify = 32,
//     ClientMessage = 33,
//     MappingNotify = 34,
//     GenericEvent = 35,
//     LASTEvent = 36
// } KeyEvent;
//
// # define NoEventMask            0L
// # define KeyPressMask           (1L << 0)
// # define KeyReleaseMask         (1L << 1)
// # define ButtonPressMask        (1L << 2)
// # define ButtonReleaseMask      (1L << 3)
// # define EnterWindowMask        (1L << 4)
// # define LeaveWindowMask        (1L << 5)
// # define PointerMotionMask      (1L << 6)
// # define PointerMotionHintMask  (1L << 7)
// # define Button1MotionMask      (1L << 8)
// # define Button2MotionMask      (1L << 9)
// # define Button3MotionMask      (1L << 10)
// # define Button4MotionMask      (1L << 11)
// # define Button5MotionMask      (1L << 12)
// # define ButtonMotionMask       (1L << 13)
// # define KeymapStateMask        (1L << 14)
// # define ExposureMask           (1L << 15)
// # define VisibilityChangeMask   (1L << 16)
// # define StructureNotifyMask    (1L << 17)
// # define ResizeRedirectMask     (1L << 18)
// # define SubstructureNotifyMask (1L << 19)
// # define SubstructureRedirectMask (1L << 20)
// # define FocusChangeMask        (1L << 21)
// # define PropertyChangeMask     (1L << 22)
// # define ColormapChangeMask     (1L << 23)
// # define OwnerGrabButtonMask    (1L << 24)

#endif
