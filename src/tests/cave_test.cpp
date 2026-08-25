#include <gtest/gtest.h>
#include "A1_Maze.h"
#include <queue>

TEST(cave, CaveClassInitWithTrueFilePath){
    EXPECT_NO_THROW(Cave cave("./fixtures/Cave10x10.cv"));
}

TEST(cave, CaveClassInitWithWrongFilePath){
    EXPECT_ANY_THROW(Cave cave("./fixtures/wrong.cv"));
}

TEST(cave, CaveClassEnoughFileRead){
    Cave cave("./fixtures/Cave10x10.cv");
    EXPECT_EQ(cave.rows(), 10);
    EXPECT_EQ(cave.cols(), 10);
}

TEST(cave, CaveClassIncompleteBottomWallsFileRead){
    EXPECT_ANY_THROW(Cave cave("./fixtures/cave_incorrect_data1.cv"));
}

TEST(cave, CaveClassIncompleteRightWallsFileRead){
    EXPECT_ANY_THROW(Cave cave("./fixtures/cave_incorrect_data2.cv"));
}

TEST(cave, CaveClassIncompleteDataRead){
    EXPECT_ANY_THROW(Cave cave("./fixtures/cave_incorrect_data3.cv"));
}


TEST(cave, CaveClassGetCellCorrectData){
    Cave cave("./fixtures/Cave4x4.cv");
    EXPECT_EQ(cave.get_call(0, 0), false);
    EXPECT_EQ(cave.get_call(0, 1), true);
    EXPECT_EQ(cave.get_call(0, 2), false);
    EXPECT_EQ(cave.get_call(0, 3), true);
    EXPECT_EQ(cave.get_call(1, 0), true);
    EXPECT_EQ(cave.get_call(1, 1), false);
    EXPECT_EQ(cave.get_call(1, 2), false);
    EXPECT_EQ(cave.get_call(1, 3), true);
    EXPECT_EQ(cave.get_call(2, 0), false);
    EXPECT_EQ(cave.get_call(2, 1), true);
    EXPECT_EQ(cave.get_call(2, 2), false);
    EXPECT_EQ(cave.get_call(2, 3), false);
    EXPECT_EQ(cave.get_call(3, 0), false);
    EXPECT_EQ(cave.get_call(3, 1), false);
    EXPECT_EQ(cave.get_call(3, 2), true);
    EXPECT_EQ(cave.get_call(3, 3), true);
}

TEST(cave, CaveClassGetCellWrongData){
    Cave cave("./fixtures/Cave4x4.cv");
    EXPECT_ANY_THROW(cave.get_call(4, 4));
}

TEST(cave, CaveClassWrongSizeGenerate){
    Cave cave;
    EXPECT_ANY_THROW(cave.generate(51, 51, 45));
    EXPECT_ANY_THROW(cave.generate(0, 0, 45));
    EXPECT_ANY_THROW(cave.generate(25, 25, 125));
}

TEST(cave, CaveClassCorrectSizeGenerate){
    Cave cave;
    EXPECT_NO_THROW(cave.generate(10, 10, 45));
}

TEST(cave, CaveClassWrongIterateTest){
    Cave cave;
    cave.generate(10, 10, 45);
    EXPECT_ANY_THROW(cave.set_birth(-1));
    EXPECT_ANY_THROW(cave.set_death(8));
    EXPECT_NO_THROW(cave.cellular_iteration());
}

TEST(cave, CaveClassIterateTest){
    Cave cave;
    cave.generate(10, 10, 45);
    EXPECT_NO_THROW(cave.set_birth(3));
    EXPECT_NO_THROW(cave.set_death(5));
    EXPECT_NO_THROW(cave.cellular_iteration());

}

TEST(cave, CaveClassReleaseTest){
    Cave cave;
    cave.generate(10, 10, 45);
    EXPECT_NO_THROW(cave.set_birth(3));
    EXPECT_NO_THROW(cave.set_death(5));
    EXPECT_NO_THROW(cave.cellular_iteration());
    cave.release();
}