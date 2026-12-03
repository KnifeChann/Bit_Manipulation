CC = gcc
CFLAGS = -std=c23 -Wall -Wextra -Wpedantic -g

TARGET = main
TEST_TARGET = test_bit_utils

OBJS = main.o bit_utils.o
TEST_OBJS = test_bit_utils.o bit_utils.o

.PHONY: all run test sanitize clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $^ -o $@

%.o: %.c bit_utils.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

sanitize:
	$(CC) $(CFLAGS) -O0 -fsanitize=address,undefined test_bit_utils.c bit_utils.c -o test_sanitized
	./test_sanitized

clean:
	rm -f *.o $(TARGET) $(TEST_TARGET) test_sanitized