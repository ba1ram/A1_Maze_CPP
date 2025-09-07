CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror -Wextra -pthread
INCLUDES = -I../backend/

SRCS = maze_test.cpp
OBJS = $(SRCS:.cpp=.o)

LIBS = -lgtest -lgtest_main -la1_maze
LDFLAGS = -L../backend/

TARGET = tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
