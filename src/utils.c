/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/21 11:06:15 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/22 15:22:24 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

t_data	*init_data(t_data *data, char *av[])
{
	data = malloc(sizeof(t_data));
	if (!data)
		return (NULL);
	data->infile = av[1];
	data->cmd1 = av[2];
	data->cmd2 = av[3];
	data->outfile = av[4];
	return (data);
}

void	cleanup(t_data *data)
{
	free(data);
}

int	access_infile(t_data *data)
{
	data->in_fd = open(data->infile, O_RDONLY);
	if (data->in_fd < 0)
		return (close(data->in_fd), 0);
	return (1);
}

int	access_outfile(t_data *data)
{
	data->out_fd = open(data->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (data->out_fd < 0)
		return (close(data->out_fd), 0);
	return (1);
}
