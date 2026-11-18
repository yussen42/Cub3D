/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 02:24:12 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:39:22 by yussen           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H
# include "minilibx-linux/mlx.h"
# include "get_next_line/get_next_line.h"
# include "libft/libft.h"
# include <fcntl.h>
# include <math.h>

# define WIN_WIDTH   1280
# define WIN_HEIGHT  720
# define MOVE_SPEED  0.05
# define ROT_SPEED   0.03
# define FOV_PLANE   0.66
# define MAX_LINES   4024
# define ID_NO 0
# define ID_SO 1
# define ID_WE 2
# define ID_EA 3
# define ID_F  4
# define ID_C  5

/* X11 event codes used with mlx_hook */
# define ON_KEYDOWN   2
# define ON_DESTROY   17
# define KEYPRESS_MASK 1

/* Linux (X11) keycodes */
# define KEY_ESC     65307
# define KEY_W       119
# define KEY_A       97
# define KEY_S       115
# define KEY_D       100
# define KEY_LEFT    65361
# define KEY_RIGHT   65363

/* [eratasoy] executer constants */
# define PLAYER_RADIUS 0.2
# define SIDE_X 0
# define SIDE_Y 1

/*
 * [eratasoy] state of the ray cast for one screen column.
 * filled by compute_ray, advanced by perform_dda, read by draw_column.
 */
typedef struct s_ray
{
	double	dx;
	double	dy;
	int		cell_x;
	int		cell_y;
	int		step_x;
	int		step_y;
	double	cross_x;
	double	cross_y;
	double	reach_x;
	double	reach_y;
	int		side;
	double	dist;
	int		slice_h;
	int		top;
	int		bottom;
	void	*tex;
	char	*tex_addr;
	int		tex_w;
	int		tex_h;
	int		tex_bpp;
	int		tex_line;
}	t_ray;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**lines;       /* [yussen] raw .cub lines, freed after parse */
	char	**map;
	int		rows;
	int		cols;
	int		player_x;      /* [yussen] grid start pos, set by check_diff_c */
	int		player_y;      /* [yussen] grid start pos, set by check_diff_c */
	char	player_dir;    /* [yussen] raw 'N','S','E','W' read from map */
	double	cam_x;         /* [eratasoy] player pos, updated every frame */
	double	cam_y;         /* [eratasoy] player pos, updated every frame */
	double	dir_x;         /* [eratasoy] viewing direction vector */
	double	dir_y;         /* [eratasoy] viewing direction vector */
	double	plane_x;       /* [eratasoy] camera plane, defines FOV width */
	double	plane_y;       /* [eratasoy] camera plane, defines FOV width */
	t_ray	ray;
	int		floor_rgb[3];  /* [yussen] parsed from F line */
	int		ceil_rgb[3];   /* [yussen] parsed from C line */
	int		floor_color;   /* [yussen] 0xRRGGBB, used in put_texture */
	int		ceil_color;    /* [yussen] 0xRRGGBB, used in put_texture */
	int		width;         /* frame buffer width, same as WIN_WIDTH */
	int		height;        /* frame buffer height, same as WIN_HEIGHT */
	void	*frame_img;    /* [yussen inits / eratasoy fills] render buffer */
	char	*frame_addr;   /* [eratasoy] raw pixel address of frame_img */
	int		frame_bpp;
	int		frame_line_len;
	int		frame_endian;
	void	*t_no;         /* [yussen] north texture image (xpm) */
	void	*t_so;         /* [yussen] south texture image */
	void	*t_we;         /* [yussen] west texture image */
	void	*t_ea;         /* [yussen] east texture image */
	char	*no_path;      /* [yussen] path string parsed from NO line */
	char	*so_path;      /* [yussen] path string parsed from SO line */
	char	*we_path;      /* [yussen] path string parsed from WE line */
	char	*ea_path;      /* [yussen] path string parsed from EA line */
	int		no_width;
	int		no_height;
	int		so_width;
	int		so_height;
	int		we_width;
	int		we_height;
	int		ea_width;
	int		ea_height;
	int		movement_count;
}	t_game;

/* main / setup / cleanup -- [yussen] */
int		main(int ac, char **av);
void	exit_error(t_game *game, char *msg);
void	free_game(t_game *game);
int		close_game(t_game *game);
void	init_game(t_game *game);
void	init_player(t_game *game);
void	init_textures(t_game *game);

/* parsing -- [yussen] */
char	**read_map(int fd, t_game *game);
int		parse_map(t_game *game, char **lines);
void	check_missing_colors(t_game *game);
int		parse_no(t_game *game, char *line);
int		parse_so(t_game *game, char *line);
int		parse_we(t_game *game, char *line);
int		parse_ea(t_game *game, char *line);
int		parse_color_line(char *line, int rgb[3]);
int		file_name_checker(char *str, char *ext);
int		flood_fill(t_game *game);
int		check_diff_c(t_game *game);
int		is_empty_line(char *line);
char	*skip_spaces(char *line);
char	*extract_path(char *line, size_t skip);
int		count_map_rows(t_game *game, char **lines, int start);
void	free_map(char **map);
void	error_map(t_game *game, int fd, char **map, char *msg);

/* render loop / hooks -- [yussen] sets up, [eratasoy] fills logic */
void	the_game(t_game *game);
void	put_texture(t_game *game);
void	put_pixel(t_game *game, int x, int y, int color);

/* raycasting -- [eratasoy] */
void	compute_ray(t_game *game, int screen_x);
void	perform_dda(t_game *game);
void	draw_column(t_game *game, int screen_x);
int		choose_texture_x(t_game *game);

/* input handlers -- [eratasoy] update cam / dir / plane fields */
void	esc_helper(t_game *game);
void	w_helper(t_game *game);
void	a_helper(t_game *game);
void	s_helper(t_game *game);
void	d_helper(t_game *game);
void	left_helper(t_game *game);
void	right_helper(t_game *game);
int		is_wall_at(t_game *game, double x, double y);

/* utils -- [yussen] */
void	free_img(t_game *game);

#endif
