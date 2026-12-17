# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sgroenve <sgroenve@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/14 14:40:46 by sgroenve          #+#    #+#              #
#    Updated: 2026/12/17 10:15:07 by sgroenve         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


CC          = cc
INCLUDES	= -I./include/
CFLAGS      = -Wall -Wextra -Werror -pthread $(INCLUDES)
NAME        = codexion
SOURCES		= main.c parse_args.c status_message.c clean_resources.c error_list_utils.c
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
