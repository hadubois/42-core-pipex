#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include <sys/wait.h>
# include "../lib/libft/include/libft.h"

typedef struct s_data
{
	char	*infile;
	char	*cmd1;
	char	*cmd2;
	char	*outfile;
	int		in_fd;
	int		out_fd;
	int		pipe_fd[2];
}	t_data;

//utils.c
t_data	*init_data(t_data *data, char *av[]);
int		open_files(t_data *data);
char	*find_path(char *cmd, char *envp[]);
char	**set_argv(char *cmd);
void	free_split(char **tab);
void	cleanup(t_data *data);
//pipex.c
int	create_pipe(t_data *data);
pid_t		create_child();
void	handle_pid1(t_data *data, pid_t pid1);
void	handle_pid2(t_data *data, pid_t pid2);

#endif
