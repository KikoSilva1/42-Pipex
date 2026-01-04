/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:07:45 by framiran          #+#    #+#             */
/*   Updated: 2025/10/03 13:37:00 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	close_pipe_and_wait(int *pipefd, int pid1, int pid2)
{
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
}

int	get_fd(char *filename, char type)
{
	int	fd;

	if (type == 'r')
		fd = open(filename, O_RDONLY);
	else
		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror("Error opening output file");
		close(fd);
		exit(1);
	}
	return (fd);
}

void	get_pipe(int *pipefd)
{
	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		exit(EXIT_FAILURE);
	}
}

int	validate_args(int argc, char *argv[])
{
	int	i;

	i = 0;
	while (i < argc)
	{
		if (argv[i] == NULL || ft_strlen(argv[i]) == 0)
			return (0);
		i++;
	}
	return (1);
}

char	**copy_word(char **array, char *start, const char *s, int *j)
{
	array[*j] = malloc(s - start + 1);
	if (!array[*j])
		return (free_arraay(array, *j));
	ft_strlcpy(array[*j], start, s - start + 1);
	(*j)++;
	return (array);
}
