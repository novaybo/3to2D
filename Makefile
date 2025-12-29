CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = $(shell pkg-config --cflags --libs sdl2) -lm
TARGET = 3to2D

SRC = $(wildcard src/*.c)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)