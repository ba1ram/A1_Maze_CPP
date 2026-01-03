#include <iostream>
#include "../backend/A1_Maze.h"
#include "httplib.h"
#include <fstream>

std::string maze_to_json(Maze& maze) {
    std::ostringstream out;

    out << "{";
    out << "\"rows\":" << maze.rows() << ",";
    out << "\"cols\":" << maze.cols() << ",";
    out << "\"right\":[";

    for (size_t r = 0; r < maze.rows(); r++) {
        out << "[";
        for (size_t c = 0; c < maze.cols(); c++) {
            out << (maze.get_call(r, c).right ? 1 : 0);
            if (c + 1 < maze.cols()) out << ",";
        }
        out << "]";
        if (r + 1 < maze.rows()) out << ",";
    }

    out << "],\"bottom\":[";

    for (size_t r = 0; r < maze.rows(); r++) {
        out << "[";
        for (size_t c = 0; c < maze.cols(); c++) {
            out << (maze.get_call(r, c).bottom ? 1 : 0);
            if (c + 1 < maze.cols()) out << ",";
        }
        out << "]";
        if (r + 1 < maze.rows()) out << ",";
    }

    out << "]}";
    return out.str();
}
std::string path_to_json(const std::vector<std::pair<int,int>>& path) {
    std::ostringstream os;
    os << "[";

    for (size_t i = 0; i < path.size(); ++i) {
        os << "{"
           << "\"row\":" << path[i].first << ","
           << "\"col\":" << path[i].second
           << "}";
        if (i + 1 < path.size()) os << ",";
    }

    os << "]";
    return os.str();
}

int main() {
    httplib::Server server;
    Maze maze;

    server.set_mount_point("/", "../gui/webSPA");
    server.Get("/maze", [&](const httplib::Request&,
                            httplib::Response& res) {
        res.set_content(maze_to_json(maze), "application/json");
    });
    server.Post("/maze/generate", [&](const httplib::Request& req, httplib::Response& res){
        try {
            int rows = std::stoi(req.get_param_value("rows"));
            int cols = std::stoi(req.get_param_value("cols"));

            maze.generate(rows, cols);
            res.set_content("Maze generated", "text/plain");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(e.what(), "text/plain");
        }
    });
    server.Post("/maze/solve", [&](const httplib::Request& req, httplib::Response& res){
        try {
            int sr = std::stoi(req.get_param_value("sr"));
            int sc = std::stoi(req.get_param_value("sc"));
            int er = std::stoi(req.get_param_value("er"));
            int ec = std::stoi(req.get_param_value("ec"));

            auto path = maze.bfs_solving({sr, sc}, {er, ec});
            res.set_content(path_to_json(path), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(e.what(), "text/plain");
        }
    });
    server.Get("/maze/export", [&](const httplib::Request&, httplib::Response& res) {
        try {
            std::string filename = "maze.txt";  // имя файла
            maze.save_to_file(filename);

            std::ifstream file(filename, std::ios::binary);
            std::ostringstream buffer;
            buffer << file.rdbuf();

            res.set_content(buffer.str(), "text/plain");
            res.set_header("Content-Disposition", "attachment; filename=\"maze.txt\"");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content(e.what(), "text/plain");
        }
    });
    server.Post("/maze/import", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            // Сохраняем тело запроса в файл
            std::string tmp_name = "maze_import.txt";
            std::ofstream ofs(tmp_name, std::ios::binary);
            ofs << req.body;  // req.body содержит все байты запроса
            ofs.close();

            maze.load_from_file(tmp_name);

            res.set_content("Maze imported", "text/plain");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content(e.what(), "text/plain");
        }
    });
    std::cout << "Server started at http://localhost:8080\n";
    server.listen("0.0.0.0", 8080);

    return 0;
}