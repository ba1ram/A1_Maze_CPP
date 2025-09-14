#include <gtest/gtest.h>
#include "A1_Maze.h"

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