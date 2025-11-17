NAME = cub3D
CC = cc 

FLAGS = -Wall -Wextra -Werror -Imlx 
IMLX =  -lmlx -framework OpenGL -framework AppKit
SRC = 	get_next_line/get_next_line.c		\
		get_next_line/get_next_line_utils.c	\
		src/core/main.c						\
		libft/ft_putstr_fd.c				\
		libft/ft_strncmp.c					\
		libft/ft_substr.c					\
		libft/libft_bonus.c					\
		libft/ft_atoi.c						\
		libft/ft_split.c				 	\
		libft/ft_memset.c					\
		src/core/cleaning.c					\
		src/core/init.c 					\
		src/core/error_msg.c 				\
		src/parser/map_extention.c 			\
		src/parser/parse_file.c				\
		src/utils/is_empty_line.c 			\
		src/utils/is_map_line.c 			\
		src/utils/is_texture_line.c 		\
		src/utils/is_color_line.c			\
		src/utils/is_valid_map.c			\
		src/utils/is_map_line2.c			\
		raycasting/tools_raycasting.c 		\
		raycasting/draw_rays.c				\
		raycasting/calculate_cast.c 		\
		raycasting/calculate_cast1.c 		\
		raycasting/init.c					\
		raycasting/raycasting_help.c		\
		raycasting/start_raycast.c			\
		raycasting/draw_rays_tools.c

HEADERS = get_next_line/get_next_line.h
HEADER1 = include/cub.h
OBJS = $(SRC:%.c=objs/%.o)
I = -I include/

all: $(NAME)

$(NAME): $(OBJS)
	$(CC)  $(OBJS) $(IMLX) -o $(NAME)

objs/%.o: %.c $(HEADERS) $(HEADER1)
	@mkdir -p $(@D)
	$(CC) $(FLAGS) -c $(I) $< -o $@ 

clean:
	rm -rf objs

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re