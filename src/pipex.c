/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 15:18:06 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/30 08:04:06 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

void	handle_child1(int infile_fd, char **av, char **envp, int *pipe_fd)
{
	char	*path;
	char	**cmd_av;

	cmd_av = ft_split(av[2], ' ');
	if (!cmd_av || !cmd_av[0])
	{
		close(infile_fd);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
		free_split(cmd_av);
		errno = ENOENT;
		perror("Error\nsplit() fail");
		exit(0);
	}
	path = find_path(cmd_av[0], envp);
	if (!path)
	{
		close(infile_fd);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
		free_split(cmd_av);
		exit(0);
	}
	dup2(infile_fd, STDIN_FILENO);
	dup2(pipe_fd[1], STDOUT_FILENO);
	close(infile_fd);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	execve(path, cmd_av, envp);
	free_split(cmd_av);
	exit(0);
}

void	handle_child2(int outfile_fd, char **av, char **envp, int *pipe_fd)
{
	char	*path;
	char	**cmd_av;

	cmd_av = ft_split(av[3], ' ');
	if (!cmd_av || !av[3][0])
	{
		close(outfile_fd);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
		perror("Error\nsplit() fail");
		exit(0);
	}
	path = find_path(cmd_av[0], envp);
	if (!path)
	{
		close(outfile_fd);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
		free_split(cmd_av);
		exit(0);
	}
	dup2(pipe_fd[0], STDIN_FILENO);
	dup2(outfile_fd, STDOUT_FILENO);
	close(outfile_fd);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	execve(path, cmd_av, envp);
	free_split(cmd_av);
	exit(0);
}

int	main(int ac, char *av[], char *envp[])
{
	int		infile_fd;
	int		outfile_fd;
	int		pipe_fd[2];
	pid_t	pid1;
	pid_t	pid2;

	(void) pid2;
	if (ac != 5)
	{
		errno = EINVAL;
		return (perror("Error"), EXIT_FAILURE);
	}
	infile_fd = open(av[1], O_RDONLY);
	if (infile_fd == -1)
		return (perror("Error\nopen(infile)"), EXIT_FAILURE);
	outfile_fd = open(av[4], O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (outfile_fd == -1)
		return (perror("Error\nopen(outfile)"), EXIT_FAILURE);
	if (pipe(pipe_fd) == -1)
		return (perror("Error\nImpossible to create pipe"), EXIT_FAILURE);
	pid1 = fork();
	if (pid1 == -1)
		return (perror("fork()"), EXIT_FAILURE);
	if (pid1 == 0)
	{
		close(outfile_fd);
		handle_child1(infile_fd, av, envp, pipe_fd);
	}
	pid2 = fork();
	if (pid2 == -1)
		return (perror("fork()"), EXIT_FAILURE);
	if (pid2 == 0)
	{
		close(infile_fd);
		handle_child2(outfile_fd, av, envp, pipe_fd);
	}
	close(infile_fd);
	close(outfile_fd);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
}
