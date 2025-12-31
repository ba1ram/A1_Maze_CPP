#include <gtest/gtest.h>
#include "A1_Maze.h"
#include <queue>

TEST(maze, MazeClassInitWithTrueFilePath){
    EXPECT_NO_THROW(Maze maze("./fixtures/maze1.mz"));
}

TEST(maze, MazeClassInitWithWrongFilePath){
    EXPECT_ANY_THROW(Maze maze("./fixtures/wrong.mz"));
}

TEST(maze, MazeClassEnoughFileRead){
    Maze maze("./fixtures/maze1.mz");
    EXPECT_EQ(maze.rows(), 10);
    EXPECT_EQ(maze.cols(), 10);
}

TEST(maze, MazeClassIncompleteBottomWallsFileRead){
    EXPECT_ANY_THROW(Maze maze("./fixtures/maze_incorrect_data1.mz"));
}

TEST(maze, MazeClassIncompleteRightWallsFileRead){
    EXPECT_ANY_THROW(Maze maze("./fixtures/maze_incorrect_data2.mz"));
}


TEST(maze, MazeClassColsValueTooSmallFileRead){
    EXPECT_ANY_THROW(Maze maze("./fixtures/maze_missing_header1.mz"));
}

TEST(maze, MazeClassRowsValueTooLargeFileRead){
    EXPECT_ANY_THROW(Maze maze("./fixtures/maze_missing_header2.mz"));
}

TEST(maze, MazeClassLowerLimitFileRead){
    EXPECT_ANY_THROW(Maze maze("./fixtures/maze_missing_header3.mz"));
}

TEST(maze, MazeClassUpperLimitFileRead){
    EXPECT_ANY_THROW(Maze maze("./fixtures/maze_missing_header4.mz"));
}

TEST(maze, MazeClassGetCellCorrectData){
    Maze maze("./fixtures/Maze4x4.mz");
    EXPECT_EQ(maze.get_call(0, 0).bottom, true);
    EXPECT_EQ(maze.get_call(0, 0).right, false);
    EXPECT_EQ(maze.get_call(0, 2).bottom, true);
    EXPECT_EQ(maze.get_call(0, 2).right, false);
    EXPECT_EQ(maze.get_call(3, 3).bottom, true);
    EXPECT_EQ(maze.get_call(3, 3).right, true);
}

TEST(maze, MazeClassGetCellWrongData){
    Maze maze("./fixtures/Maze4x4.mz");
    EXPECT_ANY_THROW(maze.get_call(4, 4));
}

TEST(maze, MazeClassWrongSizeGenerate){
    Maze maze;
    EXPECT_ANY_THROW(maze.generate(51, 51));
    EXPECT_ANY_THROW(maze.generate(0, 0));
}

TEST(maze, MazeClassWrongSaveToFile){
    Maze maze;
    EXPECT_ANY_THROW(maze.save_to_file("./fixtures/MazeSave1.mz"));
}

TEST(maze, MazeClassCorrectSaveToFile){
    Maze maze("./fixtures/Maze4x4.mz");
    EXPECT_NO_THROW(maze.save_to_file("./fixtures/MazeSave1.mz"));
}

TEST(maze, MazeClassCorrectGenerate){
    Maze maze;
    maze.generate(20, 20);

    int R = maze.rows();
    int C = maze.cols();
    int total = R * C;

    std::vector<bool> visited(total, false);
    std::queue<int> q;

    auto index = [&](int r, int c){ return r * C + c; };

    q.push(index(0,0));
    visited[index(0,0)] = true;

    int visitedCount = 0;
    int edgesCount = 0;

    while(!q.empty()){
        int v = q.front(); q.pop();
        visitedCount++;

        int r = v / C;
        int c = v % C;

        if (!maze.get_call(r, c).right && c + 1 < C) {
            edgesCount++;
            int to = index(r, c + 1);
            if(!visited[to]){
                visited[to] = true;
                q.push(to);
            }
        }

        if (c > 0 && !maze.get_call(r, c - 1).right) {
            edgesCount++;
            int to = index(r, c - 1);
            if(!visited[to]){
                visited[to] = true;
                q.push(to);
            }
        }

        if (!maze.get_call(r, c).bottom && r + 1 < R) {
            edgesCount++;
            int to = index(r + 1, c);
            if(!visited[to]){
                visited[to] = true;
                q.push(to);
            }
        }
        if (r > 0 && !maze.get_call(r - 1, c).bottom) {
            edgesCount++;
            int to = index(r - 1, c);
            if(!visited[to]){
                visited[to] = true;
                q.push(to);
            }
        }
    }

    edgesCount /= 2;

    EXPECT_EQ(visitedCount, total) << "Maze is not fully connected!";
    EXPECT_EQ(edgesCount, total - 1) << "Maze contains cycles!";
}

TEST(maze, MazeClassBFSSolvingCorrectTest){
    Maze maze("./fixtures/Maze4x4.mz");
    std::vector<std::pair<int, int>> checkPath = {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 3}, {2, 3}, {2, 2}, {3, 2}, {3, 3}};
    auto path = maze.bfs_solving({0, 0}, {3, 3});
    EXPECT_EQ(checkPath, path);
}

TEST(maze, MazeClassBFSSolvingWrongPointsTest){
    Maze maze("./fixtures/Maze4x4.mz");
    EXPECT_ANY_THROW(maze.bfs_solving({-1, 0}, {3, 3}));
    EXPECT_ANY_THROW(maze.bfs_solving({0, -1}, {3, 3}));
    EXPECT_ANY_THROW(maze.bfs_solving({0, 0}, {4, 3}));
    EXPECT_ANY_THROW(maze.bfs_solving({0, 0}, {3, 4}));
    EXPECT_ANY_THROW(maze.bfs_solving({2, 2}, {2, 2}));
}

TEST(maze, AgentClassInitTest){
    Maze maze("./fixtures/Maze4x4.mz");
    QLearningAgent agent(maze, {3, 3});
}

TEST(maze, AgentClassTrainTest){
    Maze maze("./fixtures/Maze4x4.mz");
    QLearningAgent agent(maze, {3, 3});
    agent.train(1000, 3000);
}

TEST(maze, AgentClassSolveTest){
    Maze maze("./fixtures/Maze4x4.mz");
    QLearningAgent agent(maze, {3, 3});
    EXPECT_NO_THROW(agent.train(1000, 3000));
    EXPECT_NO_THROW(agent.solve({0, 0}));
}

TEST(maze, AgentClassWrongInitTest){
    Maze maze("./fixtures/Maze4x4.mz");
    EXPECT_ANY_THROW(QLearningAgent agent(maze, {5, 3}));
}

TEST(maze, AgentClassWrongSolveTest){
    Maze maze("./fixtures/Maze4x4.mz");
    QLearningAgent agent(maze, {3, 3});
    EXPECT_NO_THROW(agent.train(1000, 3000));
    EXPECT_ANY_THROW(agent.solve({-1, 0}));
}