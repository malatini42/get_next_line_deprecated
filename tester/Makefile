CC ?= cc
RM ?= rm -f
CFLAGS ?= -Wall -Wextra -Werror
CPPFLAGS ?=
BUFFER_SIZE ?= 10
FLAGS = $(CPPFLAGS) $(CFLAGS) -I../get_next_line/include
BUILD = $(FLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE)
CORE = ../get_next_line/get_next_line.c ../get_next_line/get_next_line_utils.c

MANDATORY = $(CORE)
BONUS = ../get_next_line/bonus/*.c
ifeq ($(LINK_ARCHIVES),1)
MANDATORY = ../libgnl.a
BONUS = ../libgnl_bonus.a
endif

all: test_get_next_line

test_get_next_line: FORCE
	$(CC) $(BUILD) test_get_next_line.c $(MANDATORY) -o $@

test_get_next_line_bonus: FORCE
	$(CC) $(BUILD) -DGNL_BONUS -I../get_next_line/bonus/include \
		-I../get_next_line test_get_next_line.c $(BONUS) -o $@

test_streams: FORCE
	$(CC) $(BUILD) test_streams.c $(MANDATORY) -o $@

test_faults: FORCE
	$(CC) $(BUILD) -Dmalloc=gnl_alloc -Dfree=gnl_free -Dread=gnl_input \
		-c ../get_next_line/get_next_line_utils.c -o faults.o
	$(CC) $(BUILD) ../get_next_line/get_next_line.c faults.o test_faults.c -o $@

test: test_get_next_line test_get_next_line_bonus test_streams test_faults
	./test_get_next_line
	./test_get_next_line_bonus
	./test_streams
	./test_faults
	$(CC) $(FLAGS) -DBUFFER_SIZE=0 $(CORE) test_invalid.c -o test_invalid
	./test_invalid
	$(CC) $(FLAGS) -DBUFFER_SIZE=-1 $(CORE) test_invalid.c -o test_invalid
	./test_invalid

clean:
	$(RM) test_get_next_line test_get_next_line_bonus test_streams test_faults faults.o test_invalid

.PHONY: all test clean FORCE
