#include "Maze.h"
#include <fstream>
#include <iostream>

Maze::Maze(size_t rows, size_t cols) 
    : rowCount(rows), 
      colCount(cols), 
      walls(rows, std::vector<CallWalls>(cols, {false, false}))
{}

bool Maze::load_from_file(const std::string& fileName) {
    std::ifstream file(fileName);
    char buff[300];
    
    if(file.is_open()){
        file >> buff;
        std::cout << buff << std::endl;
        file.close();
    } else {
        return false;
    }

    return true;
}