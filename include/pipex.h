#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <errno.h>
# include <string.h>
# include "../lib/libft/include/libft.h"

char	*find_path(char *cmd, char *envp[]);
char	**set_argv(char *cmd);
void	free_split(char **tab);
#endif
