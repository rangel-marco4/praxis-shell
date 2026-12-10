CC := gcc
CFLAGS := -std=c17 -Wall -Wextra -Werror -g -Iinclude
ASAN_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer

TARGET := praxis-shell
SRCS := src/main.c src/lexer.c
OBJS := $(SRCS:.c=.o)

TEST_TARGET := tests/test_lexer
TEST_SRCS := tests/test_lexer.c src/lexer.c

.PHONY: all asan clean test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

asan: CFLAGS += $(ASAN_FLAGS)
asan: clean $(TARGET)

src/%.o: src/%.c include/lexer.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET) $(TEST_TARGET)

test: CFLAGS += $(ASAN_FLAGS)
test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRCS) include/lexer.h
	$(CC) $(CFLAGS) -o $@ $(TEST_SRCS)