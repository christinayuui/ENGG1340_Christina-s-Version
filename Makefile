# Compiler
CXX = g++

# Use pkg-config to get SDL2 compiler and linker flags
SDL2_CFLAGS = $(shell pkg-config --cflags sdl2)
SDL2_LIBS = $(shell pkg-config --libs sdl2)

# Compiler flags
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic $(SDL2_CFLAGS)

# Source files
SRCS = main.cpp word_checker.cpp win_animation.cpp

# Header files directory
INC_DIR = .

# Object files (derived from source files)
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = scrabble

# Default rule:  Build the executable
all: $(TARGET)

# Rule to link object files into the executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(SDL2_LIBS)

# Rule to compile .cpp files into .o files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

# Clean rule:  Remove object files and the executable
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets (not actual files)
.PHONY: all clean
