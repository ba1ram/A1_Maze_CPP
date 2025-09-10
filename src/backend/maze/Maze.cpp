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

    if(file.is_open()){
        if( !(file >> rowCount >> colCount) || rowCount <= 0 || colCount <= 0){
            return false;
        }   
        
        walls.assign(rowCount, std::vector<CallWalls>(colCount));
        for (size_t r = 0; r < rowCount; r++) {
            for (size_t c = 0; c < colCount; c++) {
                int val = 0;
                if(!(file >> val) || (val != 0 && val != 1)){
                    return false;
                }
                walls[r][c].right = (bool)val;
            }
        }
        for (size_t r = 0; r < rowCount; r++) {
            for (size_t c = 0; c < colCount; c++) {
                int val = 0;
                if(!(file >> val) || (val != 0 && val != 1)){
                    return false;
                }
                walls[r][c].bottom = (bool)val;
            }
        }

        file.close();
    } else {
        return false;
    }

    for(size_t i = 0; i < rowCount; i++){
        for(size_t j = 0; j < colCount; j++){
            std::cout << walls[i][j].right;
        }
        std::cout << std::endl;
    }
     std::cout << std::endl;
    for(size_t i = 0; i < rowCount; i++){
        for(size_t j = 0; j < colCount; j++){
            std::cout << walls[i][j].bottom;
        }
        std::cout << std::endl;
    }



    return true;
}