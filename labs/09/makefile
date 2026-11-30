SOURCES := $(wildcard src/*.c)
HEADER := $(wildcard include/*.h)
TARGET := bin/prog

$(TARGET): $(SOURCES) $(HEADERS)
	gcc -o $(TARGET) $(SOURCES) -Iinclude
