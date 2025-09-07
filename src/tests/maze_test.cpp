#include <gtest/gtest.h>
#include "A1_Maze.h"

TEST(maze, MazeClassInitTest){
    EXPECT_NO_THROW(Maze maze);
}

TEST(maze, MazeClassDefaultParametersInitTest){
    Maze maze;
    EXPECT_EQ(maze.rows(), 0);
    EXPECT_EQ(maze.cols(), 0);
}

TEST(maze, MazeClassAnyParametersInitTest){
    Maze maze(50, 30);
    EXPECT_EQ(maze.rows(), 50);
    EXPECT_EQ(maze.cols(), 30);
}




