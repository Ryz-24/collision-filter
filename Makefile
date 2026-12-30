CXX = g++
CXXFLAGS = -std=c++17 -O2 -pthread -Wall -Wextra -Werror -Iinclude
SRC = src/main.cpp src/Event.cpp src/CsvReader.cpp src/Filter.cpp src/Histogram.cpp
HDR = include/Particle.hpp include/Event.hpp include/CsvReader.hpp include/Filter.hpp include/Histogram.hpp
OBJ = $(SRC:.cpp=.o)

filter: $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o filter

%.o: %.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) filter

.PHONY: clean

