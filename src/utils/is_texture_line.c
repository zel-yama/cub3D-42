/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_texture_line.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zogrir <zogrir@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 13:02:45 by zogrir            #+#    #+#             */
/*   Updated: 2025/09/18 11:44:08 by zogrir           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

char	*extract_path_or_exit(char *line)
{
	char	*path;

	path = line + 2;
	while (ft_isspace(*path))
		path++;
	if (*path == '\0')
	{
		error_msg(ERR_FAILED);
		exit(1);
	}
	return (path);
}

char	*check_qotes_extention(char *path)
{
	char	*unquoted;

	if ((path[0] == '"' && path[ft_strlen(path) - 1] == '"')
		|| (path[0] == '\'' && path[ft_strlen(path) - 1] == '\''))
	{
		unquoted = ft_substr(path, 1, ft_strlen(path) - 2);
		free(path);
		path = unquoted;
	}
	while (ft_isspace(path[ft_strlen(path) - 1]))
		path[ft_strlen(path) - 1] = '\0';
	return (path);
}

static bool	assign_texture(char **tex, char *line, char *id)
{
	char	*tmp;

	if (*tex)
		return (false);
	if (!ft_strncmp(line, id, 2))
	{
		tmp = ft_strdup(extract_path_or_exit(line));
		*tex = check_qotes_extention(tmp);
		return (true);
	}
	return (false);
}

bool	parse_texture_line(t_map *data, char *line)
{
	if (assign_texture(&data->no_tex, line, "NO"))
		return (true);
	if (assign_texture(&data->so_tex, line, "SO"))
		return (true);
	if (assign_texture(&data->we_tex, line, "WE"))
		return (true);
	if (assign_texture(&data->ea_tex, line, "EA"))
		return (true);
	return (error_msg(ERR_FAILED), false);
}

bool	is_texture_line(const char *line)
{
	if (!line)
		return (false);
	while (ft_isspace(*line))
		line++;
	if (!ft_strncmp(line, "NO ", 3))
		return (true);
	if (!ft_strncmp(line, "SO ", 3))
		return (true);
	if (!ft_strncmp(line, "WE ", 3))
		return (true);
	if (!ft_strncmp(line, "EA ", 3))
		return (true);
	return (false);
}
