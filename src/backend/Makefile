CXX := g++
CXXFLAGS := -std=c++20 -Wall -Werror -Wextra

SRCS := $(wildcard ./maze/*.cpp ./cave/*.cpp)
OBJS := $(SRCS:.cpp=.o)

TARGET := liba1_maze.a

# --- Обычная сборка ---
all : $(TARGET)

$(TARGET) : $(OBJS)
	ar rcs $@ $^

%.o : %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


# --- Сборка с покрытием ---
CXXFLAGS_COVERAGE := $(CXXFLAGS) --coverage -O0 -g
OBJS_COVERAGE := $(SRCS:.cpp=.gcov.o)
TARGET_COVERAGE := liba1_maze_coverage.a

coverage: $(TARGET_COVERAGE)

$(TARGET_COVERAGE): $(OBJS_COVERAGE)
	ar rcs $@ $^

%.gcov.o: %.cpp
	$(CXX) $(CXXFLAGS_COVERAGE) -c $< -o $@

# --- Очистка ---
clean:
	rm -f $(TARGET) $(OBJS) $(TARGET_COVERAGE) $(OBJS_COVERAGE)
	rm -f ./maze/*.gcov.gcno ./maze/*.gcov.gcda
	rm -f ./cave/*.gcov.gcno ./cave/*.gcov.gcda

