/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_execve.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 07:53:55 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/30 08:02:09 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

char	**add_cmd_to_path(char **tab, char *cmd)
{
	int		i;
	char	*temp;

	cmd = ft_strjoin("/", cmd);
	if (!cmd)
		return (NULL);
	i = 0;
	while (tab[i])
	{
		temp = tab[i];
		tab[i] = ft_strjoin(tab[i], cmd);
		free(temp);
		if (!tab[i])
			return (NULL);
		++i;
	}
	free(cmd);
	cmd = NULL;
	return (tab);
}

int	check_access_to_cmd(char **tab)
{
	int	i;

	i = 0;
	while (tab[i] && access(tab[i], F_OK) == -1)
		++i;
	if (!tab[i])
		return (perror("Error\nCommand not found"), -1);
	return (i);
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
	tab = ft_split(envp[i], ':');
	temp = tab[0];
	tab[0] = strdup(tab[0] + 5);
	free(temp);
	if (!tab[0])
		return (free_split(tab), NULL);
	if (!tab)
		return (NULL);
	tab = add_cmd_to_path(tab, cmd);
	if (!tab)
		return (NULL);
	i = check_access_to_cmd(tab);
	if (i == -1)
		return (free_split(tab), NULL);
	path = ft_strdup(tab[i]);
	fprintf(stderr, "the path is {%s}\n", path);
	free_split(tab);
	return (path);
}
