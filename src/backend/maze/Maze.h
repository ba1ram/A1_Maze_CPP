#pragma once 
#include <stddef.h>
#include <vector>
#include <string>

struct CallWalls {
    bool right;
    bool bottom;
};

class Maze {
    size_t rowCount;
    size_t colCount;
    std::vector<std::vector<CallWalls>> walls;

public:
    Maze(const std::string& filePath);

    std::size_t rows() const { return rowCount; }
    std::size_t cols() const { return colCount; }


    bool load_from_file(const std::string& fileName);
};