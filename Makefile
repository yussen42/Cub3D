NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iminilibx-linux -Iget_next_line -Ilibft

LIBFT = libft/libft.a
MLX_FLAGS = -Lminilibx-linux -lmlx -lXext -lX11

SRC =	main.c\
		file_name_checker.c\
		get_next_line/get_next_line.c\
		get_next_line/get_next_line_utils.c\
		map_error.c\
		read_map.c\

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
