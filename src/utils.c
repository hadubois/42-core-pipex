/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/21 11:06:15 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/28 19:02:06 by hadubois         ###   ########.fr       */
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

int	open_files(t_data *data)
{
	data->in_fd = open(data->infile, O_RDONLY);
	if (data->in_fd < 0)
		return (close(data->in_fd), 0);
	data->out_fd = open(data->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (data->out_fd < 0)
		return (close(data->in_fd), close(data->out_fd), 0);
	return (1);
}

char	*find_path(char *cmd, char *envp[])
{
	int		i;
	char	**tab;
	char	*temp;
	char	*path;

	i = 0;
	while (envp[i] && !ft_strnstr(envp[i], "PATH=", 5))
		i++;
	printf("[%s]\n", envp[i]);
	tab = ft_split(envp[i], ':');
	if (!tab)
		return (printf("1\n"), NULL);
	cmd = ft_strjoin("/", cmd);
	if (!cmd)
		return (printf("2\n"), NULL);
	i = 0;
	while (tab[i])
	{
		temp = tab[i];
		tab[i] = ft_strjoin(tab[i], cmd);
		free(temp);
		if (!tab[i])
			return (printf("3\n"), NULL);
		++i;
	}
	i = 0;
	while (tab[i] && access(tab[i], F_OK) == -1)
		++i;
	if(!tab[i])
		return (printf("4\n"), NULL);
	path = tab[i];
	free_split(tab);
	free(cmd);
	return (path);
}

char	**set_argv(char *cmd)
{
	char	**res;
	
	res = ft_split(cmd, ' ');
	if (!res)
		return (NULL);
	return (res);
}

void	free_split(char **tab)
{
	int	i;

	i = 0;
	while(tab[i])
	{
		free(tab[i]);
		++i;
	}
	free(tab);
}

void	cleanup(t_data *data)
{
	free(data);
}
