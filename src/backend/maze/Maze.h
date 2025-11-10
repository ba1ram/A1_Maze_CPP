#pragma once 
#include <stddef.h>
#include <vector>
#include <string>
#include <numeric>

struct CallWalls {
    bool right = true;
    bool bottom = true;
};

class Maze {
    size_t rowCount;
    size_t colCount;
    std::vector<std::vector<CallWalls>> walls;

public:
    Maze() : rowCount(0), colCount(0), walls({{}}) {}
    Maze(const std::string& filePath);

    std::size_t rows() const { return rowCount; }
    std::size_t cols() const { return colCount; }

    CallWalls get_call(size_t r, size_t c);


    void load_from_file(const std::string& fileName);
    void generate(size_t rows, size_t cols);
    void printMaze();
};