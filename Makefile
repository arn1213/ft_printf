
NAME = libftprintf.a
CC = cc
CFILES = ft_printf.c \
         ft_printf_char.c \
         ft_printf_hex.c \
         ft_printf_nbr.c \
         ft_printf_ptr.c \
         ft_strlen.c
        
CFLAGS = -Wall -Wextra -Werror
OBJS = $(CFILES:%.c=%.o)

.PHONY: all
all: $(NAME)

$(NAME): $(OBJS)
	ar -rcs $(NAME) $(OBJS)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJS)

.PHONY: fclean
fclean: clean
	rm -f $(NAME)

.PHONY: re
re: fclean all
