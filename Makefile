# **************************************************************************** #
#                                   MAKEFILE                                   #
# **************************************************************************** #

NAME = pipex
SRCDIR = src
OBJDIR = obj
INCDIR = include

SRC = \
	main.c \
	pipex.c \
	utils.c \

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
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
