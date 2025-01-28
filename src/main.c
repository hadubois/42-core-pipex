/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 15:18:06 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/28 20:29:32 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	main(int ac, char *av[], char *envp[])
{
	pid_t	pid1;
	pid_t	pid2;
	char	*path;
	char	**cmd_av;
	t_data	*data;

	if (ac != 5)
		return (perror("args\n"), EXIT_FAILURE);

	data = NULL;
	data = init_data(data, av);
	if (!data)
		return(perror("init data failed\n"), EXIT_FAILURE);
	open_files(data);
	create_pipe(data);
	pid1 = fork();
	if (pid1 == -1)
		return (perror("pid1\n"), EXIT_FAILURE);
	if (pid1 == 0)
	{
		sleep(1);
		printf("in child1\n");
		dup2(data->in_fd, STDIN_FILENO);
		dup2(data->pipe_fd[1], STDOUT_FILENO);
		close(data->in_fd);
		close(data->pipe_fd[0]);
		close(data->pipe_fd[1]);
		cmd_av = ft_split(av[2], ' ');
		path = find_path(cmd_av[0], envp);
		execve(path, cmd_av, envp);
	}

	pid2 = fork();
	if (pid2 == -1)
		return (perror("pid2\n"), EXIT_FAILURE);
	if (pid2 == 0)
	{
		sleep(1);
		printf("in child2\n");
		dup2(data->out_fd, STDOUT_FILENO);
		dup2(data->pipe_fd[0], STDIN_FILENO);
		close(data->out_fd);
		close(data->pipe_fd[0]);
		close(data->pipe_fd[1]);
		cmd_av = ft_split(av[3], ' ');
		path = find_path(cmd_av[0], envp);
		execve(path, cmd_av, envp);
	}
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
	close(data->pipe_fd[0]);
	close(data->pipe_fd[1]);
	return (EXIT_SUCCESS);
}
