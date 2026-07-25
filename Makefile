CC := gcc
CFLAGS := -Wall -Wextra -Wpedantic -g
CPPFLAGS := -I./inc

TARGET := ./bin/test
SOURCES := $(wildcard ./src/*.c)

.PHONY: all hello run clean

all: $(TARGET)

hello:
	echo "Hello, World"

$(TARGET): $(SOURCES)
	mkdir -p ./bin
	$(CC) $(CFLAGS) $(CPPFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	$(TARGET)

clean:
	rm -f $(TARGET)