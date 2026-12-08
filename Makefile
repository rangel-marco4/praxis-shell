CC := gcc
CFLAGS := -std=c17 -Wall -Wextra -Werror -g -Iinclude
ASAN_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer

TARGET := praxis-shell
SRCS := src/main.c src/lexer.c
OBJS := $(SRCS:.c=.o)

.PHONY: all asan clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

asan: CFLAGS += $(ASAN_FLAGS)
asan: clean $(TARGET)

src/%.o: src/%.c include/lexer.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)