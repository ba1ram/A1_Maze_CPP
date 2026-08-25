CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror -Wextra -pthread
INCLUDES = -I../backend/
LDFLAGS = -L../backend/
LIBS = -la1_maze

SRCS = main.cpp
EXENAME = MazeServer

all: build

build:
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) -o $(EXENAME) $(LDFLAGS) $(LIBS)

rebuild:
	make clean
	maek build

clean:
	rm -rf $(EXENAME)



