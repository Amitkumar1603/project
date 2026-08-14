CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -Iinclude

SRC := $(wildcard src/*.cpp) main.cpp
OBJ := $(SRC:.cpp=.o)
TARGET := food_delivery_system

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
