# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Source files
SRC_DIR = src
SRC = $(SRC_DIR)/main.cpp $(SRC_DIR)/graph.cpp
TARGET = social_network

# Default target
all: $(TARGET)

$(TARGET): $(SRC) $(SRC_DIR)/graph.h
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	rm -f $(TARGET) *.o

.PHONY: all run clean
