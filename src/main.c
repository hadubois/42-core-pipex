/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 15:18:06 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/23 16:35:09 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	main(int ac, char *av[])
{
	int		infile_fd;
	int		outfile_fd;
	int		pipe_fd[2];
	pid_t	pid1;
	pid_t	pid2;

	(void)pid1;
	(void)pid2;
	if (ac != 5)
		return (perror("args\n"), EXIT_FAILURE);
	infile_fd = open(av[1], O_RDONLY);
	if (infile_fd == -1)
		return (perror("(infile_fd\n"), EXIT_FAILURE);
	outfile_fd = open(av[1], O_WRONLY | O_CREAT, 0666);
	if (outfile_fd == -1)
		return (perror("outfile_fd\n"), EXIT_FAILURE);
	if (pipe(pipe_fd) == -1)
		return (perror("pipe_fd\n"), EXIT_FAILURE);

	char	*path = "/bin/ls";
	char	*argv[] = {"ls", "-l", NULL};
	extern char	**environ;
	execve(path, argv, environ);

		/**
	pid1 = fork();
	if (pid1 == -1)
		return (perror("pid1\n"), EXIT_FAILURE);
	if (pid1 == 0)
	{
		dup2(infile_fd, STDIN_FILENO);
		dup2(pipe_fd[1], STDOUT_FILENO);
		close(infile_fd);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
	}

	pid2 = fork();
	if (pid2 == -1)
		return (perror("pid2\n"), EXIT_FAILURE);
	if (pid2 == 0)
	{
		dup2(outfile_fd, STDOUT_FILENO);
		dup2(pipe_fd[0], STDIN_FILENO);
		close(outfile_fd);
		close(pipe_fd[0]);
		close(pipe_fd[1]);
	}
	*/
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	return (EXIT_SUCCESS);
}
