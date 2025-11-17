/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-yama <zel-yama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 08:02:59 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/18 14:39:59 by zel-yama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB_H
# define CUB_H

# include "../get_next_line/get_next_line.h"
# include <unistd.h>
# include <stdbool.h>
# include <math.h>
# include <fcntl.h>
# include "mlx.h"
# define ERR_ARG 0
# define ERR_EXTENTION 1
# define ERR_FAILED 2
# define ERR_INVALID_EXT 3
# define ERR_MAP_ALLOC 4
# define ERR_INVALID_COLOR 5
# define ERR_INVALID_CHAR 6
# define ERR_MLX 7
# define ERR_CONFIG 8
# define ESC 53
# define UP 126
# define DOWN 125
# define LEFT 123
# define RIGHT 124
# define KEY_A 0
# define KEY_D 2
# define KEY_W 13
# define KEY_S 1
# define MAP_PIXEL 256
# define FOV 60 
# define WINDOW_H 1000
# define WINDOW_W 1000
# define SPEED_WALK 20
# define SPEED_TURN 0.04

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

typedef struct s_color
{
	int				r;
	int				g;
	int				b;
	unsigned int	color;
}	t_color;

typedef struct s_player
{
	double		x;
	double		y;
	float		rotate_angle;
	int			side_move;
	float		turn_dir;
	float		walk_dir;
	double		ray_angle;
	bool		find_vertical;
	bool		find_horizontal;
	float		turn_spd;
	int			hit_x;
	int			hit_y;
	int			tmp_x;
	int			tmp_y;
	double		x_step;
	double		y_step;
}	t_player;

typedef struct s_texture
{
	void		*img;
	char		*addr;
	int			width;
	int			height;
	int			bpp;
	int			line_len;
	int			endian;
	int			draw_start;
	int			draw_end;
	int			tex_x;
}	t_texture;

typedef struct s_map
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*no_tex;
	char		*so_tex;
	char		*ea_tex;
	char		*we_tex;
	char		*data_add;
	int			map_width;
	int			map_height;
	int			size_len;
	int			endian;
	int			bpp;
	char		**map;
	char		player_dir;
	t_color		floor_color;
	t_color		ceiling_color;
	t_list		*map_lines;
	t_player	player;
	t_texture	no_texx;
	t_texture	so_texx;
	t_texture	ea_texx;
	t_texture	we_texx;
}	t_map;

char		*get_next_line(int fd);
bool		is_line_valid(const char *line);
void		free_string_array(char **arr);
bool		skip_empty_lines(int fd, char **line, int flag);
bool		process_texture_or_color(t_map *data, char *line, int *color_count);
bool		process_map_line(t_map *data, char *line);
bool		validate_map(char **map);
int			ft_isdigit(int c);
int			ft_isascii(int c);
bool		is_duplicate_color(t_map *data, char type);
void		ft_putstr_fd(char *s, int fd);
size_t		ft_strlen(const char *s);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
char		*ft_strdup(const char *s);
char		*ft_substr(char const *s, size_t start, size_t len);
int			ft_lstsize(t_list *lst);
t_list		*ft_lstnew(void *content);
void		skip_spaces(const char **line);
bool		is_valid_color_prefix(const char *line);
bool		process_color_number(const char **line, int *i, int *num_count);
t_list		*ft_lstlast(t_list *lst);
void		ft_lstadd_back(t_list **alst, t_list *new);
int			ft_atoi(const char *s);
char		**ft_split(char const *s, char c);
bool		ft_isspace(char c);
void		*ft_memset(void *b, int c, size_t len);
void		error_msg(int flag);
void		init_data(t_map *data);
bool		parse_file(const char *filename, t_map *data);
void		cleanup_map_data(t_map *data);
bool		is_empty_line(const char *line);
bool		is_texture_line(const char *line);
bool		parse_texture_line(t_map *data, char *line);
bool		is_map_line(char *line);
bool		add_map_line(t_map *data, char *line);
bool		convert_map_list(t_map *data);
bool		parse_rgb_values(t_map *data, char **rgb, char type);
bool		validate_rgb_values(int r, int g, int b);
bool		parse_color_line(t_map *data, char *line);
bool		is_color_line(const char *line);
void		find_player_position(t_map *data);
void		draw_minimap(t_map *data);
double		degree_to_radian(double degree);
double		radian_to_degree(double radian);
void		init_casting_data(t_map *data);
void		draw_sailing_and_floor(t_map *data);
double		max_value(int x, int y);
int			check_the_wall(t_map *data, double x, double y);
int			key_press(int key, t_map *data);
int			key_release(int key, t_map *data);
void		check_is_wall(t_map *data, t_player *player,
				double new_x, double new_y);
int			is_angle_right(double angle);
int			is_angle_up(double angle);
int			is_angle_left(double angle);
int			is_angle_down(double angle);
double		my_tan(double angle);
void		init_rendering(t_map *data);
int			key_release(int key, t_map *data);
int			destroy_window(int in);
double		normalize_angle(double angle);
void		ver_xstep_ystep(double ray_angle, double *y_step, double *x_step);
double		distance_between_points(double x, double x2, double y1, double y);
void		my_put_pixel(t_map *data, int y, int x, int color);
void		set_texture(t_map *data, t_texture **tex);
void		adjust_tex_x(t_player *player, t_texture *tex);
void		set_wall_dims(t_map *data, double wall_distance, t_texture *tex);
void		draw_wall(t_map *data, int ray_index, t_texture *tex);
double		horizontal_intersection(t_player *player,
				t_map *data, double ray_angle);
double		vertical_intersection(t_player *player,
				t_map *data, double ray_angle);
void		cast_rays(t_player *player, t_map *data);
double		find_close_wall(t_player *player, t_map *data, double ray_angle);
bool		map_extension(const char *filename);
void		hor_xstep_ystep(double ray_angle, double *y_step, double *x_step);
int			while_one_rays(double *y_intersection,
				double *x_intersection, t_map *data, t_player *player);
int			while_one_ray_h(double *x_intersection, double *y_intersection,
				t_player *player, t_map *data);
#endif
