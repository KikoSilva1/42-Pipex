/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:07:43 by framiran          #+#    #+#             */
/*   Updated: 2025/11/28 15:31:29 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	fill_cmd_paths(char **argv, char **envp, char **cmd_paths)
{
	cmd_paths[0] = NULL;
	cmd_paths[1] = NULL;
	cmd_paths[2] = NULL;
	cmd_paths[0] = get_path(argv[2], envp);
	if (cmd_paths[0] == NULL)
	{
		write(2, "pipex: command not found: ", 26);
		write(2, argv[2], ft_strlen(argv[2]));
		write(2, "\n", 1);
		free_cmd_paths(cmd_paths);
		exit(127);
	}
	cmd_paths[1] = get_path(argv[3], envp);
	if (cmd_paths[1] == NULL)
	{
		write(2, "pipex: command not found: ", 26);
		write(2, argv[3], ft_strlen(argv[3]));
		write(2, "\n", 1);
		free_cmd_paths(cmd_paths);
		exit(127);
	}
}

char	*get_path(char *arg, char **envp)
{
	char	**cmd_and_flags;
	char	*cmd_path;

	cmd_and_flags = ft_split_with_quotes(arg, ' ');
	if (!cmd_and_flags)
		return (NULL);
	if (is_a_path(cmd_and_flags[0]))
		cmd_path = handle_absolute_path(cmd_and_flags[0]);
	else
		cmd_path = handle_relative_path(cmd_and_flags[0], envp);
	free_split(cmd_and_flags);
	return (cmd_path);
}

char	*handle_absolute_path(char *cmd_path)
{
	if (access(cmd_path, X_OK) == 0)
		return (ft_strdup(cmd_path));
	return (NULL);
}

char	*handle_relative_path(char *cmd, char **envp)
{
	char	*path;
	char	*cmd_path;
	char	**directories;

	path = get_path_from_env(envp);
	if (!path)
		return (NULL);
	directories = ft_split(path, ':');
	if (!directories)
		return (NULL);
	cmd_path = find_correct_path(cmd, directories);
	free_split(directories);
	return (cmd_path);
}

char	*find_correct_path(char *cmd, char **directories)
{
	int		len;
	char	*cmd_path;
	int		i;

	i = 0;
	while (directories[i] != NULL)
	{
		len = ft_strlen(directories[i]) + 1 + ft_strlen(cmd) + 1;
		cmd_path = malloc(len);
		if (!cmd_path)
			return (NULL);
		cmd_path[0] = '\0';
		ft_strlcat(cmd_path, directories[i], len);
		ft_strlcat(cmd_path, "/", len);
		ft_strlcat(cmd_path, cmd, len);
		if (access(cmd_path, X_OK) == 0)
			return (cmd_path);
		else
			free(cmd_path);
		i++;
	}
	return (NULL);
}
