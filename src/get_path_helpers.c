/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path_helpers.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:07:40 by framiran          #+#    #+#             */
/*   Updated: 2025/10/03 13:38:17 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*get_path_from_env(char **envp)
{
	int	i;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
		i++;
	}
	return (NULL);
}

char	*get_last_slash(char *arg)
{
	int	size;

	size = ft_strlen(arg);
	while (size)
	{
		if (arg[size - 1] == '/')
			return (&arg[size - 1]);
		size--;
	}
	return (NULL);
}

char	*add_flags_to_cmd_name(char *cmd_name, char **splitted_arg)
{
	char	*cmd_and_flags;
	int		total_len;
	int		i;

	total_len = ft_strlen(cmd_name);
	i = 1;
	while (splitted_arg[i])
	{
		total_len += 1;
		total_len += ft_strlen(splitted_arg[i]);
		i++;
	}
	cmd_and_flags = malloc(sizeof(char) * (total_len + 1));
	if (!cmd_and_flags)
		return (NULL);
	cmd_and_flags[0] = '\0';
	ft_strlcat(cmd_and_flags, cmd_name, total_len + 1);
	i = 1;
	while (splitted_arg[i])
	{
		ft_strlcat(cmd_and_flags, " ", total_len + 1);
		ft_strlcat(cmd_and_flags, splitted_arg[i], total_len + 1);
		i++;
	}
	return (cmd_and_flags);
}

char	**get_cmd(char *arg)
{
	char	*last_slash;
	char	**cmd_and_flags;
	char	**cmd;
	char	*new_cmd;

	cmd_and_flags = ft_split_with_quotes(arg, ' ');
	last_slash = get_last_slash(cmd_and_flags[0]);
	if (last_slash == NULL)
		return (cmd_and_flags);
	else
	{
		new_cmd = add_flags_to_cmd_name(last_slash++, cmd_and_flags);
		free_split(cmd_and_flags);
		cmd = ft_split_with_quotes(new_cmd, ' ');
		free(new_cmd);
		return (cmd);
	}
}

int	is_a_path(char *arg)
{
	char	*tmp;

	tmp = arg;
	while (*tmp != '\0')
	{
		if (*tmp == '/')
			return (1);
		tmp++;
	}
	return (0);
}
