NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS_DIR = src
SRCS = $(SRCS_DIR)/main.c \
              $(SRCS_DIR)/input_parsing.c \
              $(SRCS_DIR)/input_parsing_utils.c \
              $(SRCS_DIR)/error_handling.c \
              $(SRCS_DIR)/output.c \
              $(SRCS_DIR)/sort_small.c \
              $(SRCS_DIR)/sort_radix.c \
              $(SRCS_DIR)/stack_push.c \
              $(SRCS_DIR)/stack_swap.c \
              $(SRCS_DIR)/stack_rotate.c \
              $(SRCS_DIR)/stack_reverse_rotate.c \
              $(SRCS_DIR)/stack_utils.c

OBJS        = $(SRCS:.c=.o)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

INCLUDES = -I . -I $(LIBFT_DIR)

RM = rm -f

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(INCLUDES) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(RM) $(LIBFT)

re: fclean all

.PHONY: all clean fclean re