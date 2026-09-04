NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iminilibx-linux -Iget_next_line -Ilibft

LIBFT = libft/libft.a
MLX_FLAGS = -Lminilibx-linux -lmlx -lXext -lX11

SRC =	main.c\
		file_name_checker.c\
		read_map.c\
		map_error.c\
		exit_error.c\
		parse_map.c\
		parse_dir_tex.c\
		parse_color_line.c\
		check_diff_c.c\
		check_missing_colors.c\
		flood_fill.c\
		init_game.c\
		init_textures.c\
		free_img.c\
		get_next_line/get_next_line.c\
		get_next_line/get_next_line_utils.c\

OBJ = $(SRC:.c=.o)

all: $(LIBFT) $(NAME)

$(LIBFT):
	@make -C libft

$(NAME): $(OBJ)
	@make -C minilibx-linux
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX_FLAGS) -lm -o $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)
	@make -C libft fclean

re: fclean all
