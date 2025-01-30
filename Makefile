# **************************************************************************** #
#                                   MAKEFILE                                   #
# **************************************************************************** #

NAME = pipex
SRCDIR = src
OBJDIR = obj
INCDIR = include

SRC = pipex.c pipex_utils.c handle_execve.c

OBJ = $(SRC:%.c=$(OBJDIR)/%.o)

CC = gcc
CFLAGS = -Wall -Wextra -Werror -I$(INCDIR)

all: $(NAME)

$(NAME): $(OBJ)
	@ cd ./lib/libft && make
	@ $(CC) $(CFLAGS) -o $(NAME) $(OBJ) -L./lib/libft -lft

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@ mkdir -p $(@D)
	@ $(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	@mkdir -p $(OBJDIR)

clean:
	@ cd ./lib/libft && make clean
	rm -rf $(OBJDIR)

fclean: clean
	@ cd ./lib/libft && make fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
