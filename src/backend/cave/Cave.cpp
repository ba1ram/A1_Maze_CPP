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

void Cave::cellular_iteration(int birth, int death) {
    if (birth < 0 || birth > 7) 
        throw std::runtime_error("\"birth\" must have a value between 0 and 7");
    if (death < 0 || death > 7) 
        throw std::runtime_error("\"death\" must have a value between 0 and 7");

    std::vector<std::vector<bool>> new_cells = cells;

    for (std::size_t r = 0; r < rowCount; r++) {
        for (std::size_t c = 0; c < colCount; c++) {
            int alive_neighbors = count_alive_neighbors(r, c);
            
            if (cells[r][c]) { 
                if (alive_neighbors < death) {
                    new_cells[r][c] = false;
                }
   
            } else {
                if (alive_neighbors > birth) {
                    new_cells[r][c] = true; 
                }
               
            }
        }
    }
    cells = std::move(new_cells);
}

int Cave::count_alive_neighbors(std::size_t row, std::size_t col) const {
    int count = 0;
    
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            
            int nr = row + dr;
            int nc = col + dc;
            
            if (nr < 0 || nc < 0 || nr >= static_cast<int>(rowCount) || nc >= static_cast<int>(colCount)) {
                count++;
            } else if (cells[nr][nc]) {
                count++;
            }
        }
    }
    
    return count;
}