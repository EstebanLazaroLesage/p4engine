NAME		= power_four

CC			= cc
OPTFLAGS	= -O3 -march=native
CFLAGS		= -Wall -Wextra -Werror $(OPTFLAGS)
CPPFLAGS	= -I $(INC_DIR)

INC_DIR		= include
SRC_DIR		= src
OBJ_DIR		= obj

SRCS		= board/addcell.c \
			  board/setcell.c \
			  display/board.c \
			  display/commands.c \
			  display/prompt.c \
			  game/is_winning.c \
			  game/main.c

HEADERS		= $(INC_DIR)/bitboards.h \
			  $(INC_DIR)/display.h

OBJS		= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

debug:
	@$(MAKE) --no-print-directory fclean
	@$(MAKE) --no-print-directory all OPTFLAGS="-O0 -g3 -fsanitize=address,undefined"

clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re debug
