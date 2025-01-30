/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 07:52:51 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/30 15:28:28 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

void	handle_args_error(int ac)
{
	if (ac != 5)
	{
		errno = EINVAL;
		perror("Error");
		exit(22);
	}
}

void	handle_permission_error(char **av)
{
		ft_putstr_fd("zsh: permission denied: ", STDERR_FILENO);
		ft_putstr_fd(av[1], STDERR_FILENO);
		ft_putstr_fd("\n", STDERR_FILENO);
}


int	open_files(t_data *data, char **av)
{
	data->infile_fd = open(av[1], O_RDONLY);
	if (data->infile_fd == -1)
		return (-1);
	data->outfile_fd = open(av[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (data->outfile_fd == -1)
		return (-2);
	return (1);
}

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		split[i] = NULL;
		i++;
	}
	free(split);
	split = NULL;
}

void	close_and_free_all(t_data *data)
{
	if (!data)
		return ;
	if (data->infile_fd)
		close(data->infile_fd);
	if (data->outfile_fd)
		close(data->outfile_fd);
	if (data->pipe_fd[0])
		close(data->pipe_fd[0]);
	if (data->pipe_fd[1])
		close(data->pipe_fd[1]);
	free(data);
}
