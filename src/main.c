/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 15:18:06 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/28 16:57:41 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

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
	for (int x = 0; tab[x]; ++x)
		ft_printf("%s\n", tab[x]);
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

int	main(int ac, char *av[], char *envp[])
{ int		infile_fd; int		outfile_fd; int		pipe_fd[2];
	pid_t	pid1;
	pid_t	pid2;
	char	*path;
	char	**argv;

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

	argv = set_argv(av[2]);
	if (!argv)
		return (close(infile_fd), close(outfile_fd), close(pipe_fd[0]), close(pipe_fd[1]), perror("echec when setting ARGS\n"), EXIT_FAILURE);
	path = find_path(argv[0], envp);
	if (!path)
		return (free_split(argv), close(infile_fd), close(outfile_fd), close(pipe_fd[0]), close(pipe_fd[1]), perror("bin not found\n"), EXIT_FAILURE);

	execve(path, argv, envp);

	free_split(argv);
	close(infile_fd);
	close(outfile_fd);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	/**
	for (int i = 0; envp[i]; ++i)
		printf(">%s\n", envp[i]);
	printf("access return: %d\n", access("/home/hadubois/bin/echo", F_OK));
//	/home/hadubois/.local/funcheck/host:/home/hadubois/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin
	char	*path = "/usr/bin/echo";
	char	*argv[] = {"echo", "\nsalut\n\n", NULL};
	execve(path, argv, envp);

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
	return (EXIT_SUCCESS);
}
