CXX := g++
CXXFLAGS := -std=c++20 -Wall -Werror -Wextra

SRCS := $(wildcard ./maze/*.cpp)
OBJS := $(SRCS:.cpp=.o)

TARGET := liba1_maze.a

$(TARGET) : $(OBJS)
	ar rcs $@ $^

%.o : %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean :
	rm -f $(TARGET) $(OBJS)

