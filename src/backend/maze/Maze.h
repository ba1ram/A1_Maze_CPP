#pragma once 
#include <stddef.h>
#include <vector>
#include <string>
#include <numeric>
#include <stdexcept>
#include <iostream>


enum class Action { UP, DOWN, LEFT, RIGHT };

struct CallWalls {
    bool right = true;
    bool bottom = true;
};


class DSU {
public:

    DSU(int n) {
        if (n < 1) throw std::runtime_error("Initial number of sets cannot be less than 1");

        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; ++i) {
            parent[i] = i; 
        }
    }

    int find(int elem) {
        if (elem < 0 || elem >= (int)parent.size())
            throw std::runtime_error("Out of range");

        if (parent[elem] != elem) {
            parent[elem] = find(parent[elem]); 
        }
        return parent[elem];
    }


    void set_union(int first, int second) {
        int root1 = find(first);
        int root2 = find(second);

        if (root1 == root2) return; 

        if (rank[root1] < rank[root2]) {
            parent[root1] = root2;
        }
        else if (rank[root1] > rank[root2]) {
            parent[root2] = root1;
        }
        else {
            parent[root2] = root1;
            rank[root1]++;
        }
    }

private:
    std::vector<int> parent;
    std::vector<int> rank;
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
    bool can_move(int r, int c, Action a) const;

    void load_from_file(const std::string& path);
    void save_to_file(const std::string& path);
    void generate(size_t rows, size_t cols, int rowPossible =60, int colPossible = 40); // row 35 col 
    std::vector<std::pair<int, int>> bfs_solving(std::pair<int, int> start, std::pair<int, int> end);
};