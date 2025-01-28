/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/21 11:06:15 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/28 18:49:08 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	create_pipe(t_data *data)
{
	if (pipe(data->pipe_fd) < 0)
		return (0);
	printf("pipe_fd[0] = %d, pipe_fd[1] = %d\n", data->pipe_fd[0], data->pipe_fd[1]);
	return (1);
}

pid_t	create_child()
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		return (-1);
	return (pid);
}

void	handle_pid1(t_data *data, pid_t pid1)
{
	if (pid1 == -1)
		return ;
	if (pid1 == 0)
	{
		dup2(data->in_fd, STDIN_FILENO);
		dup2(data->pipe_fd[1], STDOUT_FILENO);
		close(data->pipe_fd[0]);
		close(data->pipe_fd[1]);
		sleep(2);
		write(1, "Hello World!\n", 13);
		exit(0);
	}
}

void	handle_pid2(t_data *data, pid_t pid2)
{

	if (pid2 == -1)
		return ;
	if (pid2 == 0)
	{
		dup2(data->out_fd, STDOUT_FILENO);
		dup2(data->pipe_fd[0], STDIN_FILENO);
		close(data->pipe_fd[1]);
		sleep(5);
		exit(0);
	}
}
