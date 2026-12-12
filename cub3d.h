/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42istanbul.com.tr>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 02:24:12 by yussen            #+#    #+#             */
/*   Updated: 2026/11/17 16:39:22 by yussen           ###   ########.tr       */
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

# define ON_KEYDOWN   2
# define ON_DESTROY   17
# define KEYPRESS_MASK 1

# define KEY_ESC     65307
# define KEY_W       119
# define KEY_A       97
# define KEY_S       115
# define KEY_D       100
# define KEY_LEFT    65361
# define KEY_RIGHT   65363

# define SIDE_X 0
# define SIDE_Y 1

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
	char	**lines;
	char	**map;
	int		rows;
	int		cols;
	int		player_x;
	int		player_y;
	char	player_dir;
	double	cam_x;
	double	cam_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	t_ray	ray;
	int		floor_rgb[3];
	int		ceil_rgb[3];
	int		floor_color;
	int		ceil_color;
	int		width;
	int		height;
	void	*frame_img;
	char	*frame_addr;
	int		frame_bpp;
	int		frame_line_len;
	int		frame_endian;
	void	*t_no;
	void	*t_so;
	void	*t_we;
	void	*t_ea;
	char	*no_path;
	char	*so_path;
	char	*we_path;
	char	*ea_path;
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

int		main(int ac, char **av);
void	exit_error(t_game *game, char *msg);
void	free_game(t_game *game);
int		close_game(t_game *game);
void	init_game(t_game *game);
void	init_player(t_game *game);
void	init_textures(t_game *game);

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

void	the_game(t_game *game);
void	put_texture(t_game *game);
void	put_pixel(t_game *game, int x, int y, int color);

void	compute_ray(t_game *game, int screen_x);
void	perform_dda(t_game *game);
void	draw_column(t_game *game, int screen_x);
int		choose_texture_x(t_game *game);

void	esc_helper(t_game *game);
void	w_helper(t_game *game);
void	a_helper(t_game *game);
void	s_helper(t_game *game);
void	d_helper(t_game *game);
void	left_helper(t_game *game);
void	right_helper(t_game *game);
int		is_wall_at(t_game *game, double x, double y);

void	free_img(t_game *game);

#endif
