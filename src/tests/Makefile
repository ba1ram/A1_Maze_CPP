CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror -Wextra -pthread

SRCS = maze_test.cpp
OBJS = $(SRCS:.cpp=.o)

LIBS = -lgtest -lgtest_main

TARGET = tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
