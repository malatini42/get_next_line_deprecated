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
CONFIG = .gnl-buffer-size

all: $(NAME)

$(NAME): $(OBJ)
	$(AR) rcs $@ $(OBJ)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(OBJ_BONUS)
	$(AR) rcs $@ $(OBJ_BONUS)

ifneq ($(shell cat $(CONFIG) 2>/dev/null),$(BUFFER_SIZE))
$(NAME) $(BONUS_NAME) $(OBJ) $(OBJ_BONUS): FORCE
$(CONFIG): FORCE
	$(RM) $(OBJ) $(OBJ_BONUS)
	@printf '%s\n' '$(BUFFER_SIZE)' > $@
endif

%.o: %.c get_next_line/include/get_next_line.h $(CONFIG)
	$(CC) $(CPPFLAGS) $(CFLAGS) -Iget_next_line -D BUFFER_SIZE=$(BUFFER_SIZE) -c $< -o $@

test: all bonus
	$(MAKE) -C tester test LINK_ARCHIVES=1

norminette:
	norminette get_next_line

clean:
	$(RM) $(OBJ) $(OBJ_BONUS) $(CONFIG)
	$(MAKE) -C tester clean

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean
	$(MAKE) all

.PHONY: FORCE all bonus test norminette clean fclean re
