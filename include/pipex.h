/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hadubois <hadubois@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 07:58:08 by hadubois          #+#    #+#             */
/*   Updated: 2025/01/30 15:28:45 by hadubois         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

typedef struct s_data
{
	int		infile_fd;
	int		outfile_fd;
	int		pipe_fd[2];

}	t_data;

void	handle_args_error(int ac);
int		open_files(t_data *data, char **av);
void	free_split(char **split);
void	close_and_free_all(t_data *data);

char	*find_path(char *cmd, char *envp[]);
#endif
