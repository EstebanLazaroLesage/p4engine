NAME	= p4engine
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -O3 -march=native -Iinclude

SRCS	= src/ai/best_move.c \
		  src/ai/minimax.c \
		  src/board/landing_bit.c \
		  src/board/play_move.c \
		  src/display/choose_side.c \
		  src/display/commands.c \
		  src/display/display_board.c \
		  src/display/run_prompt.c \
		  src/game/is_winning_move.c \
		  src/game/main.c

OBJS	= $(SRCS:src/%.c=obj/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# every object is rebuilt when a header changes
obj/%.o: src/%.c $(wildcard include/*.h)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# rebuild without optimization, with debug info and the sanitizers
debug: fclean
	@$(MAKE) --no-print-directory CFLAGS="-Wall -Wextra -Werror -O0 -g3 \
		-fsanitize=address,undefined -Iinclude"

clean:
	@rm -rf obj

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re debug
