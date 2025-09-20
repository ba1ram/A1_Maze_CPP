#include "Maze.h"
#include <fstream>
#include <iostream>

Maze::Maze(const std::string& filePath) {
    if(!load_from_file(filePath))
        throw std::runtime_error("Не удалось загрузить лабиринт из файла: " + filePath);
}



CallWalls Maze::get_call(size_t r, size_t c){
    return walls.at(r).at(c);
}


bool Maze::load_from_file(const std::string& path) {
    std::ifstream file(path);

    if(!file.is_open()) return false;

    if( !(file >> rowCount >> colCount) || rowCount <= 0 || rowCount > 50 || colCount <= 0 || colCount > 50) return false;
    
    walls.assign(rowCount, std::vector<CallWalls>(colCount));
    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount; c++) {
            int val = 0;
            if(!(file >> val) || (val != 0 && val != 1)) return false;
            walls[r][c].right = (bool)val;
        }
    }
    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount; c++) {
            int val = 0;
            if(!(file >> val) || (val != 0 && val != 1)) return false;
            walls[r][c].bottom = (bool)val;
        }
    }
    
    if(!file.eof()) return false; 

    return true;
}