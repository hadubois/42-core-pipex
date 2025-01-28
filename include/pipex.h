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
void	cleanup(t_data *data);
int		access_outfile(t_data *data);
int		access_infile(t_data *data);
t_data	*init_data(t_data *data, char *av[]);
//pipex.c
int		create_child();
int		create_pipe(t_data *data);
void	handle_pid2(t_data *data, pid_t pid2);
void	handle_pid1(t_data *data, pid_t pid1);

#endif
