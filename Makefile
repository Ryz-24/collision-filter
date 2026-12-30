NAME		= filter

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++17 -O2 -pthread -Iinclude

SRCS		= src/main.cpp src/Event.cpp src/CsvReader.cpp \
			  src/Filter.cpp src/Histogram.cpp
HDRS		= include/Particle.hpp include/Event.hpp include/CsvReader.hpp \
			  include/Filter.hpp include/Histogram.hpp
OBJS		= $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
