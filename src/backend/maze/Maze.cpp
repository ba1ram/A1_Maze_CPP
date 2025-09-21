#include "Maze.h"
#include <fstream>
#include <iostream>

Maze::Maze(const std::string& filePath) {
    load_from_file(filePath);
}



CallWalls Maze::get_call(size_t r, size_t c){
    return walls.at(r).at(c);
}


void Maze::load_from_file(const std::string& path) {
    std::ifstream file(path);

    if(!file.is_open()) throw std::runtime_error("Failed to open file: " + path);

    if( !(file >> rowCount >> colCount) || rowCount <= 0 || rowCount > 50 || colCount <= 0 || colCount > 50) 
        throw std::runtime_error("Invalid data in file: " + path);
    
    walls.assign(rowCount, std::vector<CallWalls>(colCount));
    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount; c++) {
            int val = 0;
            if(!(file >> val) || (val != 0 && val != 1)) 
                throw std::runtime_error("Invalid data in file: " + path);
            walls[r][c].right = (bool)val;
        }
    }
    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount; c++) {
            int val = 0;
            if(!(file >> val) || (val != 0 && val != 1)) 
                throw std::runtime_error("Invalid data in file: " + path);
            walls[r][c].bottom = (bool)val;
        }
    }
    
    if(!file.eof()) 
        throw std::runtime_error("Invalid data in file: " + path);
}