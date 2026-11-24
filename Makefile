NAME = ft_malcolm
CC = cc
CFLAGS = -Wall -Werror -Wextra

CSOURCES = main.c ft_atoi.c ft_memcmp.c ft_memset.c ft_memcpy.c ft_strlen.c ft_strlcpy.c logging.c parsing.c

COBJECTS = $(CSOURCES:.c=.o)

all: $(NAME)

$(NAME): $(COBJECTS)
		@echo "Compiling..."
		@$(CC) $(CFLAGS) $(COBJECTS) -o $(NAME)

%.o: %.c ft_malcolm.h
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "Deleting Object Files."
	@rm -rf $(COBJECTS)

fclean:
	@echo "Deleting All."
	@rm -rf $(NAME) $(COBJECTS)
re: fclean all