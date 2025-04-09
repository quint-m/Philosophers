# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: qmennen <qmennen@student.codam.nl>         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/26 15:38:37 by qmennen           #+#    #+#              #
#    Updated: 2025/04/09 14:02:08 by qmennen          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	philo
CC			=	cc
CCFLAG		=	-Wall -Wextra -Werror

HDR_DIR		=	./includes/


SRC_DIR		=	./src/
SRC_FILE	=	util.c thread.c routine.c program.c philosopher.c main.c fork.c validation.c system.c

SOURCES		=	$(addprefix $(SRC_DIR), $(SRC_FILE))


OBJ_DIR		=	./obj/
OBJ_FILE	=	$(patsubst %.c, %.o, $(SRC_FILE))
OBJECTS		=	$(addprefix $(OBJ_DIR), $(OBJ_FILE))


all			:	$(NAME)

$(NAME)		:	$(OBJECTS)
		@$(CC) $(CCFLAG) $(OBJECTS) -o $(NAME) -I$(HDR_DIR)
		@echo "\033[0;92m* $(NAME) program file was created *\033[0m"

$(OBJ_DIR)	:
		@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c | $(OBJ_DIR)
		@printf "* compiling $< *\r"
		@$(CC) $(CCFLAG) -c $< -o $@ -I$(HDR_DIR)

clean		:
		@rm -rf $(OBJ_DIR)
		@echo "\033[0;91m* $(NAME) object files was deleted *\033[0m"

fclean		:	clean
		rm -rf $(NAME)
		@echo "\033[0;91m* $(NAME) was deleted *\033[0m"

re			:	fclean all

.PHONY:	all clean fclean re
