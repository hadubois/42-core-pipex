/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 15:18:06 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/28 19:05:31 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	main(int ac, char *av[], char *envp[])
{
	pid_t	pid1;
	pid_t	pid2;
	char	*path;
	char	**cmd_av;

	if (ac != 5)
		return (perror("args\n"), EXIT_FAILURE);

	init_data();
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
		cmd_av = ft_split(av[2], ' ');
		path = find_path(cmd_av[0], envp);
		execve(path, cmd_av, envp);
	}

	/**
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
		execve(path, argv, envp);
	}
	*/
	waitpid(pid1, NULL, 0);
	return (EXIT_SUCCESS);
}
