CC ?= cc
AR ?= ar
RM ?= rm -f
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS ?=
BUFFER_SIZE ?= 10

NAME = libgnl.a
BONUS_NAME = libgnl_bonus.a
SRC = get_next_line/get_next_line.c get_next_line/get_next_line_utils.c
SRC_BONUS = get_next_line/bonus/get_next_line_bonus.c \
	get_next_line/bonus/get_next_line_utils_bonus.c
OBJ = $(SRC:.c=.o)
OBJ_BONUS = $(SRC_BONUS:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(AR) rcs $@ $(OBJ)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(OBJ_BONUS)
	$(AR) rcs $@ $(OBJ_BONUS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) -c $< -o $@

test:
	$(MAKE) -C tester test

norminette:
	norminette get_next_line

clean:
	$(RM) $(OBJ) $(OBJ_BONUS)
	$(MAKE) -C tester clean

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus test norminette clean fclean re
