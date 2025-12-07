CXX = g++
CXXFLAGS = -Iinclude -Wall -std=c++17

# Detect OS
UNAME_S := $(shell uname -s)

# SFML paths per OS
ifeq ($(UNAME_S),Darwin)  # macOS
    SFML_INCLUDE = -I/opt/homebrew/include
    SFML_LIB = -L/opt/homebrew/lib -lsfml-graphics -lsfml-window -lsfml-system
else ifeq ($(UNAME_S),Linux)  # Linux
    SFML_INCLUDE =
    SFML_LIB = -lsfml-graphics -lsfml-window -lsfml-system
else ifneq (,$(findstring MINGW,$(UNAME_S)))  # Windows (MinGW)
    SFML_INCLUDE = -IC:/Path/To/SFML/include
    SFML_LIB = -LC:/Path/To/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system
endif

# Add SFML include to compiler flags
CXXFLAGS += $(SFML_INCLUDE)
LDFLAGS = $(SFML_LIB)

# Shared source files
SRCS = src/Vector2D.cpp src/body.cpp src/integrator.cpp src/orbitutils.cpp
OBJS = $(SRCS:.cpp=.o)

# Default target
all: test

# Test executable
test: $(OBJS) src/test.cpp
	$(CXX) $(CXXFLAGS) $(OBJS) src/test.cpp -o test

# Graphics executable (SFML)
graphics: $(OBJS) src/Graphics.cpp
	$(CXX) $(CXXFLAGS) $(OBJS) src/Graphics.cpp -o graphics $(LDFLAGS)

graphics_rk: $(OBJS) src/graphics_rk4_test.cpp
	$(CXX) $(CXXFLAGS) $(OBJS) src/graphics_rk4_test.cpp -o graphics_rk $(LDFLAGS)

# Generic object compilation
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean all objects and executables
clean:
	rm -f $(OBJS) test graphics
