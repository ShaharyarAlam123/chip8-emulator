CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LIBS = -lSDL2
TARGET = chip8
SRCS = main.c chip8.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)