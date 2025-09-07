#pragma once 
#include <stddef.h>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

struct CallWalls{
    bool right;
    bool bottom;
};

class Maze {
    size_t rowCount;
    size_t colCount;
    std::vector<std::vector<CallWalls>> walls;

public:
    Maze(size_t rows, size_t cols) : 
        rowCount(rows), 
        colCount(cols), 
        walls(rows, std::vector<CallWalls>(cols, {false, false}))
    {}

    std::size_t rows() const { return rowCount; }
    std::size_t cols() const { return colCount; }

    bool load_from_file(const std::string& fileName){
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

};

