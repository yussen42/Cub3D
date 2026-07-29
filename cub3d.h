#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include "../minilibx-linux/mlx.h"
/* # include "../libft/libft.h" -- uncomment once ready */

/* ==================== GENERAL CONSTANTS ==================== */

# define WIN_WIDTH   1280
# define WIN_HEIGHT  720

# define MAP_EMPTY   '0'
# define MAP_WALL    '1'
# define MAP_SPACE   ' '

# define KEY_ESC     65307
# define KEY_W       119
# define KEY_A       97
# define KEY_S       115
# define KEY_D       100
# define KEY_LEFT    65361
# define KEY_RIGHT   65363

# define MOVE_SPEED  0.05
# define ROT_SPEED   0.03

/* ==================== [YUSSEN] IMAGE / TEXTURE BUFFER ====================
   Shared struct for both the on-screen frame buffer (eratasoy fills this
   pixel by pixel) and loaded textures (wall images). Created in init_mlx.c,
   read/written inside the ray-casting functions. */

typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

/* ==================== [YUSSEN] TEXTURE SET ====================
   4 directional textures + floor/ceiling colors. The parser reads these
   from the .cub file and fills the path/rgb fields; during init, paths are
   loaded into t_img via mlx_xpm_file_to_image. eratasoy picks the right
   t_img from textures[] based on the wall hit direction and renders it. */

typedef enum e_wall_dir
{
	DIR_NORTH = 0,
	DIR_SOUTH = 1,
	DIR_WEST  = 2,
	DIR_EAST  = 3
}	t_wall_dir;

typedef struct s_scene
{
	char	*tex_path[4];   /* indices correspond to the t_wall_dir enum */
	t_img	textures[4];    /* loaded texture images (filled during init) */
	int		floor_rgb[3];
	int		ceil_rgb[3];
	int		floor_color;    /* pre-converted mlx pixel format (0xRRGGBB) */
	int		ceil_color;     /* same as above */
}	t_scene;

/* ==================== [YUSSEN] MAP ====================
   Raw map grid + dimensions + info finalized after validate_map().
   eratasoy only reads this struct (grid[y][x] for wall checks),
   never writes / modifies it. */

typedef struct s_map
{
	char	**grid;
	int		height;         /* number of rows */
	int		width;          /* length of the longest row -- may not be rectangular */
}	t_map;

/* ==================== [ERATASOY] PLAYER / CAMERA ====================
   Player position and direction vectors. x,y get their initial value from
   parse_map() (filled by yussen), then movement/rotation functions
   (eratasoy) update them. dir_x/dir_y and plane_x/plane_y are the classic
   DDA raycasting camera vectors: dir = viewing direction, plane = camera
   plane that defines the FOV (perpendicular to dir). */

typedef struct s_player
{
	double	x;              /* float position on the grid (e.g. 3.5) */
	double	y;
	double	dir_x;          /* viewing direction vector */
	double	dir_y;
	double	plane_x;        /* camera plane (defines FOV width) */
	double	plane_y;
	char	start_dir;      /* 'N','S','E','W' -- raw direction read during parsing (yussen) */
}	t_player;

/* ==================== [ERATASOY] SINGLE RAY DATA ====================
   DDA data computed once per screen column (screen x coordinate).
   Used only in eratasoy's ray-casting files; the parser/init side doesn't
   need to know about it, though yussen may read it later for
   debugging/minimap purposes. */

typedef struct s_ray
{
	double		camera_x;    /* in [-1, 1], the screen column's position on the camera plane */
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;       /* the grid cell the ray is currently in */
	int			map_y;
	double		side_dist_x; /* DDA algorithm variables */
	double		side_dist_y;
	double		delta_dist_x;
	double		delta_dist_y;
	double		perp_wall_dist; /* perpendicular distance, for fisheye correction */
	int			step_x;      /* +1 / -1 */
	int			step_y;
	int			side;        /* 0 = hit an x-side wall (east/west), 1 = hit a y-side wall (north/south) */
	t_wall_dir	wall_dir;    /* final direction computed from side + step (used for texture selection) */
}	t_ray;

/* ==================== MAIN GAME STRUCT ====================
   The single central struct shared by both sides. mlx/win are initialized
   by yussen; frame is filled by eratasoy every frame and pushed to the
   window via yussen's render_frame() (or the mlx_put_image_to_window call). */

typedef struct s_game
{
	void		*mlx;        /* [YUSSEN] */
	void		*win;        /* [YUSSEN] */
	t_img		frame;       /* [YUSSEN inits / ERATASOY fills] render buffer */
	t_map		map;         /* [YUSSEN] */
	t_scene		scene;       /* [YUSSEN] */
	t_player	player;      /* [YUSSEN inits / ERATASOY updates] */
}	t_game;

/* ==================== [YUSSEN] PARSING PROTOTYPES ==================== */

int		parse_file(char *path, t_game *game);
int		parse_identifiers(char **lines, t_game *game);
int		parse_texture_line(char *line, t_game *game);
int		parse_color_line(char *line, int rgb[3]);
int		parse_map(char **lines, t_game *game);
int		validate_map_chars(t_map *map);
int		validate_map_closed(t_game *game);
int		count_player_start(t_map *map, t_player *player, int *px, int *py);

/* ==================== [YUSSEN] INIT PROTOTYPES ==================== */

int		init_mlx(t_game *game);
int		init_textures(t_game *game);
int		init_player(t_game *game);
void	init_hooks(t_game *game);

/* ==================== [ERATASOY] RAYCASTING / RENDER PROTOTYPES ==================== */

void	render_frame(t_game *game);
void	compute_ray(t_game *game, t_ray *ray, int screen_x);
void	perform_dda(t_game *game, t_ray *ray);
void	draw_column(t_game *game, t_ray *ray, int screen_x);
int		choose_texture_x(t_game *game, t_ray *ray);

/* ==================== [ERATASOY] MOVEMENT / INPUT PROTOTYPES ==================== */

int		key_press_handler(int keycode, t_game *game);
int		close_handler(t_game *game);
void	move_player(t_game *game, double move_dir);
void	rotate_player(t_game *game, double rot_angle);
int		is_wall_at(t_map *map, double x, double y);

/* ==================== [YUSSEN] UTILS / ERROR PROTOTYPES ==================== */

void	error_exit(char *msg);
void	free_map(t_game *game);
void	free_split(char **arr);

#endif
