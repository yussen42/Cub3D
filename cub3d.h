/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                             :+:      :+:    :+:  */
/*                                                    +:+ +:+         +:+     */
/*   By: yussen <yussen@student.42.tr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 02:24:12 by yussen            #+#    #+#             */
/*   Updated: 2026/07/30 02:24:12 by yussen           ###   ########.tr       */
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
# define ID_NO 0
# define ID_SO 1
# define ID_WE 2
# define ID_EA 3
# define ID_F  4
# define ID_C  5

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		rows;
	int		cols;
	int		player_x;      /* [yussen] grid start pos, filled by read_map */
	int		player_y;      /* [yussen] grid start pos, filled by read_map */
	char	player_dir;    /* [yussen] raw 'N','S','E','W' read from map */
	double	cam_x;         /* [eratasoy] continuous player pos, updated every frame */
	double	cam_y;         /* [eratasoy] continuous player pos, updated every frame */
	double	dir_x;         /* [eratasoy] viewing direction vector */
	double	dir_y;         /* [eratasoy] viewing direction vector */
	double	plane_x;       /* [eratasoy] camera plane, defines FOV width */
	double	plane_y;       /* [eratasoy] camera plane, defines FOV width */
	int		floor_rgb[3];  /* [yussen] parsed from F line */
	int		ceil_rgb[3];   /* [yussen] parsed from C line */
	int		floor_color;   /* [yussen] pre-converted 0xRRGGBB, ready to use in put_texture */
	int		ceil_color;    /* [yussen] pre-converted 0xRRGGBB, ready to use in put_texture */
	int		width;         /* frame buffer width, same as WIN_WIDTH */
	int		height;        /* frame buffer height, same as WIN_HEIGHT */
	void	*frame_img;    /* [yussen inits / eratasoy fills] main render buffer, mlx image */
	char	*frame_addr;   /* [eratasoy] raw pixel address of frame_img, written column by column */
	int		frame_bpp;
	int		frame_line_len;
	int		frame_endian;
	void	*t_no;         /* [yussen] north texture image, loaded via mlx_xpm_file_to_image */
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

/* main / setup -- [yussen] */
int		main(int ac, char **av);
void	check_error(t_game *game);
void	exit_error(t_game *game);
void	init_game(t_game *game, int fd);

/* parsing -- [yussen] */
char	**read_map(int fd, t_game *game);
int		parse_map(t_game *game, char **lines);
int		parse_identifiers(t_game *game, char **lines);
void	check_missing_colors(t_game *game);
int		parse_texture_line(t_game *game, char *line);
int		parse_no(t_game *game, char *line);
int		parse_so(t_game *game, char *line);
int		parse_we(t_game *game, char *line);
int		parse_ea(t_game *game, char *line);
int		parse_color_line(char *line, int rgb[3]);
int		file_name_checker(char *str);
int		flood_fill(t_game *game);
int		check_diff_c(t_game *game);
void	ft_free_temp(char **str);
void	free_map(char **map);
void	error_map(t_game *game, int fd, char **map);

/* render loop / hooks -- shared, mostly [yussen] sets up, [eratasoy] fills logic */
void	the_game(t_game *game);
void	put_texture(t_game *game);

/* raycasting -- [eratasoy] */
void	compute_ray(t_game *game, int screen_x);
void	perform_dda(t_game *game);
void	draw_column(t_game *game, int screen_x);
int		choose_texture_x(t_game *game);

/* input handlers -- [eratasoy] updates cam_x/cam_y/dir_x/dir_y/plane_x/plane_y */
void	esc_helper(t_game *game);
void	w_helper(t_game *game);
void	a_helper(t_game *game);
void	s_helper(t_game *game);
void	d_helper(t_game *game);
void	left_helper(t_game *game);
void	right_helper(t_game *game);
int		is_wall_at(t_game *game, double x, double y);

/* utils -- [yussen] */
int		ft_strlen_new(char *str);
void	free_img(t_game *game);

#endif
