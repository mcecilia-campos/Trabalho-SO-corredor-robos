CC = gcc
CFLAGS = -Wall -Wextra -g -pthread
TARGET = corredor

SRCS = main.c corredor.c robo.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

exeRobos: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) 32

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all exeRobos clean