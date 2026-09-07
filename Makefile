NAME    = gnl.a
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror
SOURCES = get_next_line.c get_next_line_utils.c  main.c
OBJS    = $(SOURCES:%.c=%.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re:
	fclean all
