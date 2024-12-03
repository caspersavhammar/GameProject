CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra -Wpedantic -g
SFMLFLAGS=-lsfml-graphics -lsfml-window -lsfml-system

# Directories
SRC_DIR=src/src
INCLUDE_DIR=src/include
BIN_DIR=bin

# Add include directory to compiler flags
CXXFLAGS += -I$(INCLUDE_DIR)

# Main target
TARGET=$(BIN_DIR)/game.out

$(TARGET): main.cc
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) main.cc $(SRC_DIR)/Game.cc $(SRC_DIR)/**/*.cc -o $(TARGET) $(SFMLFLAGS)

.PHONY: clean
clean:
	rm -rf $(BIN_DIR)
