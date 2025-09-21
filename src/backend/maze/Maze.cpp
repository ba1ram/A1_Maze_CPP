#include "Maze.h"
#include <fstream>
#include <iostream>
#include <random>
#include <list>
#include <algorithm>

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

void Maze::generate(size_t rows, size_t cols){
    if(rows <= 0 || rows > 50 || cols <= 0 || cols > 50) 
        throw std::runtime_error("Invalid matrix size");

    rowCount = rows;
    colCount = cols;

    walls.assign(rowCount, std::vector<CallWalls>(colCount));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);   // bool has_wall = dist(gen);

    std::vector<std::vector<int>> matrix;
    matrix.assign(rowCount, std::vector<int>(colCount));
    int index = 1;

    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount; c++) {
            matrix[r][c] = index;
            index++;
        }
    }

    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount - 1; c++) {
            if (dist(gen)) {
                if (matrix[r][c] != matrix[r][c + 1]) {
                    walls[r][c].right = false;
                    matrix[r][c + 1] = matrix[r][c];
                }
            }
        }

        
        for (size_t c = 0; c < colCount; c++) {
            int count = 0;
            if (c > 0 && matrix[r][c] == matrix[r][c - 1]) continue;
            for (size_t j = c; j < colCount; j++) {
                if (matrix[r][c] == matrix[r][j])
                    count++;
            }
            if (count == 1) {
                walls[r][c].bottom = false;
                if (r + 1 < rowCount) matrix[r + 1][c] = matrix[r][c];
            }
            else {
                for (size_t j = c; j < colCount; j++) {
                    if (matrix[r][j] == matrix[r][c] && dist(gen)) {
                        walls[r][j].bottom = false;
                        if (r + 1 < rowCount) matrix[r + 1][j] = matrix[r][j];
                    }
                }
            }
        }
        
    }

}


