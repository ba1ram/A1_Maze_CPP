#include "Cave.h"
#include <fstream>
#include <random>


Cave::Cave(const std::string& filePath) {
    load_from_file(filePath);
}

bool Cave::get_call(std::size_t r, std::size_t c){
    return cells.at(r).at(c);
}

void Cave::load_from_file(const std::string& path) {
    std::ifstream file(path);

    if(!file.is_open()) throw std::runtime_error("Failed to open file: " + path);

    if( !(file >> rowCount >> colCount) || rowCount <= 0 || rowCount > 50 || colCount <= 0 || colCount > 50) 
        throw std::runtime_error("Invalid data in file: " + path);
    
    cells.assign(rowCount, std::vector<bool>(colCount));
    for (size_t r = 0; r < rowCount; r++) {
        for (size_t c = 0; c < colCount; c++) {
            int val = 0;
            if(!(file >> val) || (val != 0 && val != 1)) 
                throw std::runtime_error("Invalid data in file: " + path);
            cells[r][c] = (bool)val;
        }
    }
    
    if(!file.eof()) 
        throw std::runtime_error("Invalid data in file: " + path);
}


void Cave::save_to_file(const std::string& path){
    if(rowCount == 0 || colCount == 0 || cells.size() == 0) throw std::runtime_error("There is no active maze to save");
    std::ofstream file(path);

    if(!file.is_open()) throw std::runtime_error("Failed to open/create file: " + path);

    file << rowCount << " " << colCount << std::endl;
    
    for(std::size_t r = 0; r < rowCount; r++){
        for(std::size_t c = 0; c < colCount; c++){
            file << (int)cells[r][c] << " ";
        }
        file << std::endl;
    }
}

void Cave::generate(std::size_t rows, std::size_t cols, int chance) {
    if (rows <= 0 || rows > 50 || cols <= 0 || cols > 50) 
        throw std::runtime_error("Invalid matrix size");
    if (chance < 0 || chance > 100)
        throw std::runtime_error("\"chance\" must have a value between 0 and 100");

    rowCount = rows;
    colCount = cols;
    cells.assign(rowCount, std::vector<bool>(colCount, {false}));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 100);

    for(std::size_t r = 0; r < rowCount; r++){
        for(std::size_t c = 0; c < colCount; c++){ 
            cells[r][c] = (dist(gen) < chance ? true : false);
        }
    }
}

void Cave::cellular_iteration(int birth, int death){
    if(birth < 0 || birth > 7) throw std::runtime_error("\"birth\" must have a value between 0 and 7");
    if(death < 0 || death > 7) throw std::runtime_error("\"death\" must have a value between 0 and 7");

    for(std::size_t r = 0; r < rowCount; r++){
        for(std::size_t c = 0; c < colCount; c++){ 
            if(cells[r][c]){
                int helfCount = 0;
                if(r == 0 || cells[r - 1][c]) helfCount++;
                if((r == 0 && c == colCount - 1) || cells[r - 1][c + 1]) helfCount++;
                if(c == colCount - 1 || cells[r][c + 1]) helfCount++;
                if((r == rowCount - 1 && c == colCount - 1) || cells[r + 1][c + 1]) helfCount++;
                if(r == rowCount - 1 || cells[r + 1][c]) helfCount++;
                if((r == rowCount - 1 && c == 0) || cells[r + 1][c - 1]) helfCount++;
                if(c == 0 || cells[r][c - 1]) helfCount++;
                if((r == 0 && c == 0) || cells[r - 1][c - 1]) helfCount++;

                if(helfCount < death) cells[r][c] = false;
            }
            else{
                int deathCount = 0;
                if(r == 0 || cells[r - 1][c]) deathCount++;
                if((r == 0 && c == colCount - 1) || cells[r - 1][c + 1]) deathCount++;
                if(c == colCount - 1 || cells[r][c + 1]) deathCount++;
                if((r == rowCount - 1 && c == colCount - 1) || cells[r + 1][c + 1]) deathCount++;
                if(r == rowCount - 1 || cells[r + 1][c]) deathCount++;
                if((r == rowCount - 1 && c == 0) || cells[r + 1][c - 1]) deathCount++;
                if(c == 0 || cells[r][c - 1]) deathCount++;
                if((r == 0 && c == 0) || cells[r - 1][c - 1]) deathCount++;

                if(deathCount > birth) cells[r][c] = true;
            }
        }
    }
}