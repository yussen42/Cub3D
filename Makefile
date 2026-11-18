NAME		= cub3D
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
CPPFLAGS	= -Iminilibx-linux -Iget_next_line -Ilibft

LIBFT		= libft/libft.a
MLX_DIR		= minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11

# tmp_stubs.c: eratasoy'un kodu merge edilince bu satiri SIL
SRC =	main.c\
		file_name_checker.c\
		read_map.c\
		map_error.c\
		exit_error.c\
		parse_map.c\
		parse_utils.c\
		parse_dir_tex.c\
		parse_color_line.c\
		check_diff_c.c\
		check_missing_colors.c\
		flood_fill.c\
		init_game.c\
		init_player.c\
		init_textures.c\
		the_game.c\
		put_texture.c\
		free_img.c\
		raycast_setup.c\
		raycast_dda.c\
		map_query.c\
		draw_wall.c\
		player_turn.c\
		tmp_stubs.c\
		get_next_line/get_next_line.c\
		get_next_line/get_next_line_utils.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX_FLAGS) -lm -o $(NAME)

$(OBJ): cub3d.h

$(LIBFT):
	@make -C libft

$(MLX):
	@make -C $(MLX_DIR)

clean:
	rm -rf $(OBJ)
	@make -C libft clean

fclean: clean
	rm -rf $(NAME)
	@make -C libft fclean

re: fclean all

.PHONY: all clean fclean re
