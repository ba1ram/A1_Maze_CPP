#include "Maze.h"
#include <fstream>
#include <iostream>
#include <random>
#include <list>
#include <algorithm>
#include <map>
#include <set>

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

void Maze::save_to_file(const std::string& path){
    if(rowCount == 0 || colCount == 0 || walls.size() == 0) throw std::runtime_error("There is no active maze to save");
    std::ofstream file(path);

    if(!file.is_open()) throw std::runtime_error("Failed to open/create file: " + path);

    file << rowCount << " " << colCount << std::endl;
    
    for(std::size_t r = 0; r < rowCount; r++){
        for(std::size_t c = 0; c < colCount; c++){
            file << (int)walls[r][c].right << " ";
        }
        file << std::endl;
    }
    file << std::endl;

    for(std::size_t r = 0; r < rowCount; r++){
        for(std::size_t c = 0; c < colCount; c++){
            file << (int)walls[r][c].bottom << " ";
        }
        file << std::endl;
    }
}

void Maze::generate(size_t rows, size_t cols) {
    if (rows <= 0 || rows > 50 || cols <= 0 || cols > 50) 
        throw std::runtime_error("Invalid matrix size");

    rowCount = rows;
    colCount = cols;
    walls.assign(rowCount, std::vector<CallWalls>(colCount, {true, true}));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);

    DSU sets(rowCount * colCount);
    for(std::size_t r = 0; r < rowCount; r++){
        std::map<int, int> countInSet;
        std::set<int> loweredDown;

        // Соединяем по горизонтали
        for(std::size_t c = 0; c < colCount; c++){ 
            int curIndex = c + r * colCount;
            if(c > 0 && sets.find(curIndex - 1) != sets.find(curIndex)){
                if(r == rowCount - 1 ||  dist(gen) == true){
                    sets.set_union(curIndex - 1, curIndex);
                    walls[r][c - 1].right = false;
                }
            }
            countInSet[sets.find(curIndex)]++;
        }

        // Соединяем по вртикали
        for(std::size_t c = 0; c < colCount && r < rowCount - 1; c++){ 
            int curIndex = c + r * colCount;
            if(sets.find(curIndex + colCount) == sets.find(curIndex)) continue;
            bool openFlag = false;

            if(countInSet[sets.find(curIndex)] == 1 && loweredDown.count(sets.find(curIndex)) == 0) {
                openFlag = true;
            }
            else{
                openFlag = dist(gen);
                if(openFlag){
                    loweredDown.insert(sets.find(curIndex));
                }
                countInSet[sets.find(curIndex)]--;
            }

            if(openFlag){
                sets.set_union(curIndex, curIndex + colCount);
                walls[r][c].bottom = false;   
            }
        }

    }
}

