#pragma once 
#include <stddef.h>
#include <vector>
#include <string>
#include <numeric>

struct CallWalls {
    bool right = true;
    bool bottom = true;
};


class UnionFind{
public:
    UnionFind(int n){
        parent.resize(n);
        size.resize(n, 1);
        std::iota(parent.begin(), parent.end(), 0);
    }


    int find(int x){
        if(parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unionSet(int x, int y){
        x = find(x);
        y = find(y);

        if(x == y) return;
            
        if(size[x] < size[y])
            std::swap(x, y);
    
        parent[y] = x;
        size[x] += size[y];


    }

    int setSize(int x){
        int root = find(x);
        return size[root];
    }

private:
    std::vector<int> parent;
    std::vector<int> size;
};

class Maze {
    size_t rowCount;
    size_t colCount;
    std::vector<std::vector<CallWalls>> walls;

public:
    Maze() : rowCount(0), colCount(0), walls({{}}) {}
    Maze(const std::string& filePath);

    std::size_t rows() const { return rowCount; }
    std::size_t cols() const { return colCount; }

    CallWalls get_call(size_t r, size_t c);


    void load_from_file(const std::string& fileName);
    void generate(size_t rows, size_t cols);
    void printMaze();
};