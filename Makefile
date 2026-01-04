# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: framiran <framiran@student.42porto.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/13 15:02:17 by framiran          #+#    #+#              #
#    Updated: 2025/10/02 16:22:46 by framiran         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME    = pipex

CC      = cc
CFLAGS  = -Wall -Wextra -Werror -g -I. -ILibft

LIBFT_DIR = Libft
LIBFT     = $(LIBFT_DIR)/libft.a

SRCS = src/get_path.c \
       src/get_path_helpers.c \
       src/main.c \
       src/main_helpers.c \
       src/mem_managers.c \
	   src/ft_split_with_quotes.c

OBJS = $(SRCS:.c=.o)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
