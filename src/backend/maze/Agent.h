#pragma once 
#include "Maze.h"
#include <array>
#include <random>


class QLearningAgent {
public:
    QLearningAgent(const Maze& maze, std::pair<int, int> goal);

    void train(int episodes, int maxSteps);

    std::vector<std::pair<int,int>> solve(std::pair<int,int> start) const;

private:
    const Maze& maze_;
    std::pair<int, int> goal_;

    double alpha_;
    double gamma_;
    double epsilon_;

    std::vector<std::vector<std::array<double, 4>>> q_;

    std::mt19937 gen_;

    double max_q(std::pair<int,int> s) const;

    std::vector<Action> available_actions(int r, int c) const;
    Action best_action(int r, int c,  const std::vector<Action>& actions) const;
    Action choose_action(int r, int c);
    double reward(std::pair<int,int> s2) const;
    std::pair<int,int> move(std::pair<int,int> s, Action a) const;
};