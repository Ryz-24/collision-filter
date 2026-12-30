CXX = g++
CXXFLAGS = -std=c++17 -O2 -pthread -Wall -Wextra -Werror
SRC = main.cpp Event.cpp CsvReader.cpp Filter.cpp Histogram.cpp
HDR = Particle.hpp Event.hpp CsvReader.hpp Filter.hpp Histogram.hpp
OBJ = $(SRC:.cpp=.o)

filter: $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o filter

%.o: %.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) filter

.PHONY: clean

