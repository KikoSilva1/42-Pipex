/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:04:16 by framiran          #+#    #+#             */
/*   Updated: 2025/10/03 12:52:39 by framiran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <fcntl.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <stddef.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <sys/wait.h>
# include "libft.h"

typedef struct s_exec_ctx
{
	char	*cmd_path;
	char	**cmd_args;
	int		fd;
	int		*pipefd;
	char	**envp;
}	t_exec_ctx;

int		get_fd(char *filename, char type);
void	get_pipe(int *pipefd);
char	*get_path_from_env(char **envp);
char	*find_correct_path(char *cmd, char **directories);
void	run_first_cmd(t_exec_ctx ctx);
void	run_scnd_cmd(t_exec_ctx ctx);
void	close_pipe_and_wait(int *pipefd, int pid1, int pid2);
char	**get_cmd(char *raw_cmd);
void	fill_cmd_paths(char **argv, char **envp, char **cmd_paths);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
void	handle_forks(int *files_fds, int *pipefd, char **argv, char **envp);
char	**ft_split(char const *s, char c);
size_t	ft_strlen(const char *s);
char	**get_cmd(char *arg);
void	free_split(char **split);
void	free_stuff(char **cmd_paths, char **cmd1, char **cmd2);
char	*get_path(char *arg, char **envp);
int		validate_args(int argc, char *argv[]);
int		is_a_path(char *arg);
char	*get_last_slash(char *arg);
char	*get_path_without_flags(char *arg);
char	**ft_split_with_quotes(const char *s, char c);
void	set_in_word(char **start, int *in_word, char *s);
char	**copy_word(char **array, char *start, const char *s, int *j);
char	**fill_arraay(char **array, const char *s);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
char	**free_arraay(char **array, int last_index);
char	*handle_absolute_path(char *cmd);
char	*handle_relative_path(char *cmd, char **envp);
void	free_cmd_paths(char **cmd_paths);
#endif
