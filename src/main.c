/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 15:18:06 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/29 15:29:24 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

void	free_split(char **split)
{
	int	i;

	if (!split)
		return;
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

char	**add_cmd_to_path(char **tab, char *cmd)
{
	int	i;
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
	if(!tab[i])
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

void	handle_child1(int infile_fd, char **av, char **envp, int *pipe_fd)
{
	char	*path;
	char	**cmd_av;

	ft_printf("==========In child1==========\n");

	cmd_av = ft_split(av[2], ' ');
	for (int x = 0; cmd_av[x]; ++x)
		ft_printf("The cmd_av %s\n", cmd_av[x]);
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

	usleep(1000);
	ft_printf("==========In child2==========\n");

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
