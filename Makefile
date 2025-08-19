NAME = philo
CC = cc
CFLAGS = -pthread -Wall -Wextra -Werror -O3
SRC = main.c actions.c utils_1.c utils_2.c monitor.c mutexes.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
