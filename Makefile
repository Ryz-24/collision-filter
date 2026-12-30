NAME		= filter

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++17 -O2 -pthread -Iinclude

SRCS		= src/main.cpp src/Event.cpp src/CsvReader.cpp \
			  src/Filter.cpp src/Histogram.cpp
HDRS		= include/Particle.hpp include/Event.hpp include/CsvReader.hpp \
			  include/Filter.hpp include/Histogram.hpp
OBJS		= $(SRCS:.cpp=.o)

TEST		= run_tests
TEST_OBJS	= tests/tests.o src/Event.o src/CsvReader.o src/Filter.o

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $(TEST) $(TEST_OBJS)
	./$(TEST)

clean:
	rm -f $(OBJS) $(TEST_OBJS)

fclean: clean
	rm -f $(NAME) $(TEST)

re: fclean all

.PHONY: all clean fclean re test
