# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: paboute <paboute@student.s19.be>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/28 18:00:00 by paboute           #+#    #+#              #
#    Updated: 2025/06/04 14:35:06 by paboute          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= philo

CC		= cc
CFLAGS  = -Wall -Wextra -Werror -Iinclude

SRCDIR	= src
OBJDIR	= obj

SRCFILES = main.c init.c init_philo.c parsing.c philo_action.c eat.c thread.c utils.c
SRCS	= $(addprefix $(SRCDIR)/, $(SRCFILES))
OBJS	= $(addprefix $(OBJDIR)/, $(SRCFILES:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
