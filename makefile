CXX = g++
CXXFLAGS = -Iinclude -Wall

SRC = src/test.cpp src/Vector2D.cpp src/body.cpp src/integrator.cpp src/orbitutils.cpp
OBJ = $(SRC:.cpp=.o)

TARGET = simulator

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)