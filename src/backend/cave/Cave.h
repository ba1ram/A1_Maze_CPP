#pragma once
#include <vector>
#include <string>

class Cave{
    std::size_t rowCount;
    std::size_t colCount;
    std::vector<std::vector<bool>> cells;
public:
    Cave() : rowCount(0), colCount(0), cells({{false}}) {}

    Cave(const std::string& filePath);

    std::size_t rows() const { return rowCount; }
    std::size_t cols() const { return colCount; }

    bool get_call(std::size_t r, std::size_t c);

    void load_from_file(const std::string& path);
    void save_to_file(const std::string& path);
    void generate(std::size_t rows, std::size_t cols, int chance );
    int count_alive_neighbors(std::size_t row, std::size_t col) const;
    void cellular_iteration(int birth, int death);
};