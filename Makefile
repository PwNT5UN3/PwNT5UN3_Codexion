# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mawelsch <mawelsch@student.42heilbronn.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/12 02:31:24 by mawelsch          #+#    #+#              #
#    Updated: 2026/02/12 23:56:52 by mawelsch         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -Oz

SRC = coders/main.c \
coders/coders.c \
coders/dongle.c \
coders/scheduler.c \
coders/thread_manager.c \
coders/utils.c \
coders/monitor.c

.PHONY: all bonus clean fclean re

all: $(NAME)

$(NAME):
	$(CC) $(CFLAGS) -o $(NAME) $(SRC)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all