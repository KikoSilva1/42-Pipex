/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:07:48 by framiran          #+#    #+#             */
/*   Updated: 2025/10/03 12:50:07 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char *argv[], char *envp[])
{
	int	files_fds[2];
	int	pipefd[2];

	if (argc != 5 || validate_args(argc, argv) == 0)
	{
		write(1, "Error, usage: ./pipex infile.txt", 33);
		write(1, " <1st cmd> <scnd cmd> outfile.txt\n", 35);
		return (1);
	}
	files_fds[0] = get_fd(argv[1], 'r');
	files_fds[1] = get_fd(argv[4], 'w');
	get_pipe(pipefd);
	handle_forks(files_fds, pipefd, argv, envp);
}

void	handle_forks(int *files_fds, int *pipefd, char **argv, char **envp)
{
	char		**cmd_paths;
	char		**cmd1;
	char		**cmd2;
	int			pids[2];
	t_exec_ctx	ctx;

	cmd_paths = malloc(3 * sizeof(char *));
	cmd_paths[2] = NULL;
	fill_cmd_paths(argv, envp, cmd_paths);
	cmd1 = get_cmd(argv[2]);
	cmd2 = get_cmd(argv[3]);
	ctx = (t_exec_ctx){cmd_paths[0], cmd1, files_fds[0], pipefd, envp};
	pids[0] = fork();
	if (pids[0] == 0)
		run_first_cmd(ctx);
	pids[1] = fork();
	ctx = (t_exec_ctx){cmd_paths[1], cmd2, files_fds[1], pipefd, envp};
	if (pids[1] == 0)
		run_scnd_cmd(ctx);
	free_stuff(cmd_paths, cmd1, cmd2);
	close_pipe_and_wait(pipefd, pids[0], pids[1]);
}

void	run_first_cmd(t_exec_ctx ctx)
{
	close(ctx.pipefd[0]);
	if (dup2(ctx.fd, STDIN_FILENO) == -1)
		perror("dup2 infile");
	if (dup2(ctx.pipefd[1], STDOUT_FILENO) == -1)
		perror("dup2 pipe write end");
	close(ctx.fd);
	execve(ctx.cmd_path, ctx.cmd_args, ctx.envp);
	perror("execve (first command)");
	exit(1);
}

void	run_scnd_cmd(t_exec_ctx ctx)
{
	close(ctx.pipefd[1]);
	if (dup2(ctx.fd, STDOUT_FILENO) == -1)
		perror("dup2 outfile");
	if (dup2(ctx.pipefd[0], STDIN_FILENO) == -1)
		perror("dup2 pipe read end");
	close(ctx.fd);
	execve(ctx.cmd_path, ctx.cmd_args, ctx.envp);
	perror("execve (second command)");
	exit(1);
}

char	**free_arraay(char **array, int last_index)
{
	while (last_index-- > 0)
		free(array[last_index]);
	free(array);
	return (NULL);
}
