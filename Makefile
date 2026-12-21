# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sgroenve <sgroenve@student.codam.nl>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/21 12:21:06 by sgroenve          #+#    #+#              #
#    Updated: 2026/12/21 18:08:38 by sgroenve         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC          = cc
INCLUDES	= -I./include/
CFLAGS      = -Wall -Wextra -Werror -pthread $(INCLUDES)
NAME        = codexion
SOURCES		= main.c parse_args.c status_message.c clean_resources.c error_list_utils.c \
				sim_data.c helpers.c heap.c dongle.c coder.c coder_utils.c monitor.c threads.c arbiter.c
SOURCES		:= $(addprefix ./src/, $(SOURCES))
OBJECTS		= $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(OBJECTS)
	cc -o $(NAME) $(OBJECTS)

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all
