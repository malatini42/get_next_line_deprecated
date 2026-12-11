CC ?= cc
RM ?= rm -f
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS ?=
BUFFER_SIZE ?= 10

TEST = test_get_next_line
BONUS_TEST = test_get_next_line_bonus
SRC = ../get_next_line/get_next_line.c \
	../get_next_line/get_next_line_utils.c test_get_next_line.c
SRC_BONUS = ../get_next_line/bonus/get_next_line_bonus.c \
	../get_next_line/bonus/get_next_line_utils_bonus.c test_get_next_line.c

all: $(TEST)

$(TEST): $(SRC)
	$(CC) $(CPPFLAGS) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) -I../get_next_line/include $(SRC) -o $@

$(BONUS_TEST): $(SRC_BONUS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -D GNL_BONUS -D BUFFER_SIZE=$(BUFFER_SIZE) -I../get_next_line/bonus/include $(SRC_BONUS) -o $@

test: $(TEST) $(BONUS_TEST)
	./$(TEST)
	./$(BONUS_TEST)

clean:
	$(RM) $(TEST) $(BONUS_TEST)

.PHONY: all test clean
