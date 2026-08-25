#pragma once
#include <vector>
#include <string>

class Cave{
    std::size_t rowCount;
    std::size_t colCount;
    std::size_t birthLimit;
    std::size_t deathLimit;
    std::vector<std::vector<bool>> cells;
public:
    Cave() : rowCount(0), colCount(0), cells({{false}}) {}

    Cave(const std::string& filePath);

    void release();

    std::size_t rows() const { return rowCount; }
    std::size_t cols() const { return colCount; }
    std::size_t birth() const { return birthLimit; }
    std::size_t death() const { return deathLimit; }
    void set_birth(int b);
    void set_death(int d);

    bool get_call(std::size_t r, std::size_t c);

    void load_from_file(const std::string& path);
    void generate(std::size_t rows, std::size_t cols, int chance );
    int count_alive_neighbors(std::size_t row, std::size_t col) const;
    void cellular_iteration();
};