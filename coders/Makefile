NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
RM = rm -rf


INCLUDES = -Iincludes
SRC_DIR = src
OBJ_DIR = objs

SRC =	codexion.c \
		parse.c \
		init.c \
		cleanup.c \
		utils.c \
		heap.c \
		dongles.c \
		routine.c \
		monitor.c

SRCS = $(addprefix $(SRC_DIR)/, $(SRC))
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)


all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)


$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re