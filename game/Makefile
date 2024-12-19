# Compiler
CXX=g++
# Compile flags
CXXFLAGS=-std=c++17 -Wall -Wextra -Wpedantic -g
# SFML flags
SFMLFLAGS=-lsfml-graphics -lsfml-window -lsfml-system

# Directories
SRC_DIR=src/src
INC_DIR=src/include
BIN_DIR=bin
OBJ_DIR=$(BIN_DIR)/obj

# Locate all source files
SRCS := $(shell find $(SRC_DIR) -name '*.cc')
HDRS := $(shell find $(INC_DIR) -name '*.h')

# Generate object file names
OBJS := $(SRCS:$(SRC_DIR)/%.cc=$(OBJ_DIR)/%.o)

# Add include directory to compiler flags
CXXFLAGS += -I$(INC_DIR)

# Game output file
TARGET=$(BIN_DIR)/game.out

# Compile main game
$(TARGET): main.cc $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $(TARGET) $(SFMLFLAGS)

# Compile all object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cc $(HDRS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -rf $(BIN_DIR)

# Tvinga make att använda parallella jobb med `NUM_CORES`
MAKEFLAGS += -j$(NUM_CORES)