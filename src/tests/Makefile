CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror -Wextra -pthread
INCLUDES = -I../backend/

SRCS = maze_test.cpp cave_test.cpp
OBJS = $(SRCS:.cpp=.o)

# --- Обычная сборка тестов ---
LIBS = -lgtest -lgtest_main -la1_maze
LDFLAGS = -L../backend/
TARGET = tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# --- Сборка тестов с покрытием ---
CXXFLAGS_COVERAGE = $(CXXFLAGS) --coverage -O0 -g
OBJS_COVERAGE = $(SRCS:.cpp=.gcov.o)
LIBS_COVERAGE = -lgtest -lgtest_main -la1_maze_coverage
TARGET_COVERAGE = tests_coverage

coverage: $(TARGET_COVERAGE) coverage_html

$(TARGET_COVERAGE): $(OBJS_COVERAGE)
	$(CXX) $(CXXFLAGS_COVERAGE) -o $@ $^ $(LDFLAGS) $(LIBS_COVERAGE)

%.gcov.o: %.cpp
	$(CXX) $(CXXFLAGS_COVERAGE) $(INCLUDES) -c $< -o $@

# --- Генерация HTML отчёта ---
coverage_html:
	./$(TARGET_COVERAGE)
	lcov --capture --directory ../backend --directory . --output-file coverage.info
	lcov --remove coverage.info '/usr/*' '*/tests/*' --output-file coverage.filtered.info
	genhtml coverage.filtered.info --output-directory coverage-report

# --- Очистка ---
clean:
	rm -f $(OBJS) $(OBJS_COVERAGE) $(TARGET) $(TARGET_COVERAGE)
	rm -f ./*.gcno ./*.gcda
	rm -f coverage.info coverage.filtered.info
	rm -rf coverage-report
