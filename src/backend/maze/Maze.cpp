#include "Maze.h"
#include <fstream>
#include <iostream>
#include <random>
#include <list>
#include <algorithm>
#include <map>
#include <set>
#include <queue>

Maze::Maze(const std::string& filePath) {
    load_from_file(filePath);
}



CallWalls Maze::get_call(size_t r, size_t c){
    return walls.at(r).at(c);
}

bool Maze::can_move(int r, int c, Action a) const {
    switch (a) {
        case Action::RIGHT:
            return c + 1 < (int)colCount && !walls[r][c].right;
        case Action::LEFT:
            return c > 0 && !walls[r][c - 1].right;
        case Action::DOWN:
            return r + 1 < (int)rowCount && !walls[r][c].bottom;
        case Action::UP:
            return r > 0 && !walls[r - 1][c].bottom;
    }
    return false;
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

void Maze::generate(size_t rows, size_t cols, int rowPossible, int colPossible) {
    if (rows <= 0 || rows > 50 || cols <= 0 || cols > 50) 
        throw std::runtime_error("Invalid matrix size");

    rowCount = rows;
    colCount = cols;
    walls.assign(rowCount, std::vector<CallWalls>(colCount, {true, true}));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 100);

    DSU sets(rowCount * colCount);
    for(std::size_t r = 0; r < rowCount; r++){
        std::map<int, int> countInSet;
        std::set<int> loweredDown;

        // Соединяем по горизонтали
        for(std::size_t c = 0; c < colCount; c++){ 
            int curIndex = c + r * colCount;
            if(c > 0 && sets.find(curIndex - 1) != sets.find(curIndex)){
                if(r == rowCount - 1 ||  dist(gen) < rowPossible){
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
                openFlag = dist(gen) < colPossible;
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

std::vector<std::pair<int, int>> Maze::bfs_solving(std::pair<int, int> start, std::pair<int, int> end){
    if (start.first < 0 || start.first >= (int)rowCount || start.second < 0 || start.second >= (int)colCount) throw std::runtime_error("Incorrect coordinates of the starting point");
    if (end.first < 0 || end.first >= (int)rowCount || end.second < 0 || end.second >= (int)colCount) throw std::runtime_error("Incorrect coordinates of the ending point");
    if (start == end) throw std::runtime_error("The start and end points cannot coincide");
    // Кинуть исключение если координаты за пределами матрица или равны друг другу
    std::vector<std::pair<int, int>> path = {};

    std::queue<std::pair<int, int>> cells;
    cells.push(start);

    std::vector<std::vector<bool>> visited(rowCount, std::vector<bool>(colCount, false));
    visited[start.first][start.second] = true;

    std::vector<std::vector<std::pair<int, int>>> parent(rowCount, std::vector<std::pair<int,int>>(colCount, {-1, -1}));

    std::pair<int, int> current;
    while(!cells.empty()){
        current = cells.front();
        cells.pop();
        if(current == end) break;

        if(current.second + 1 < (int)colCount && walls[current.first][current.second].right == false){
            if(visited[current.first][current.second + 1] == false){
                visited[current.first][current.second + 1] = true;
                parent[current.first][current.second + 1] = current;
                cells.push({current.first, current.second + 1});
            }
        }
        if(current.first + 1 < (int)rowCount && walls[current.first][current.second].bottom == false){
            if(visited[current.first + 1][current.second] == false){
                visited[current.first + 1][current.second] = true;
                parent[current.first + 1][current.second] = current;
                cells.push({current.first + 1, current.second});
            }
        }
        if(current.first > 0 && walls[current.first - 1][current.second].bottom == false){
            if(visited[current.first - 1][current.second] == false){
                visited[current.first - 1][current.second] = true;
                parent[current.first - 1][current.second] = current;
                cells.push({current.first - 1, current.second});
            }
        }
        if(current.second > 0 && walls[current.first][current.second - 1].right == false){
            if(visited[current.first][current.second - 1] == false){
                visited[current.first][current.second - 1] = true;
                parent[current.first][current.second - 1] = current;
                cells.push({current.first, current.second - 1});
            }
        }
    }

    if (parent[end.first][end.second] == std::pair{-1,-1}) 
        return {};

    current = end;
    while(current != start){
        path.push_back(current);
        current = parent[current.first][current.second];
    }

    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}
