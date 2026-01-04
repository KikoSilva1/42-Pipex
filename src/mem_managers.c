/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem_managers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:12:49 by framiran          #+#    #+#             */
/*   Updated: 2025/10/03 13:04:47 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_cmd_paths(char **cmd_paths)
{
	if (cmd_paths[0])
		free(cmd_paths[0]);
	if (cmd_paths[1])
		free(cmd_paths[1]);
	free(cmd_paths);
}

void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	free_stuff(char **cmd_paths, char **cmd1, char **cmd2)
{
	free_cmd_paths(cmd_paths);
	free_split(cmd1);
	free_split(cmd2);
}
