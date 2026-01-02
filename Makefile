# Compiler settings
CC = gcc
CFLAGS = -Iinclude -Wall -Wextra

# Target executable name
TARGET = xor_tool.exe

# Files
SRCS = main.c src/xorcrypt.c
OBJS = $(SRCS:.c=.o)

# Default rule: Build the program
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Rule for object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up built files
clean:
	del /f $(TARGET) src\*.o *.o
