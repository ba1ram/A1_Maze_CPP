#include "Agent.h"
#include <random>
QLearningAgent::QLearningAgent(const Maze& maze,
                               std::pair<int, int> goal)
    : maze_(maze), goal_(goal),
      alpha_(0.1), gamma_(0.9), epsilon_(1.0) {

    if (goal.first < 0 || goal.first >= (int)maze_.rows() ||
        goal.second < 0 || goal.second >= (int)maze_.cols()) {
        throw std::runtime_error("Goal is out of maze bounds");
    }

    q_.resize(maze_.rows(),
              std::vector<std::array<double, 4>>(
                  maze_.cols(), {0.0, 0.0, 0.0, 0.0}));
}


std::vector<Action> QLearningAgent::available_actions(int r, int c) const {
    std::vector<Action> actions;

    if (maze_.can_move(r, c, Action::UP))    actions.push_back(Action::UP);
    if (maze_.can_move(r, c, Action::RIGHT)) actions.push_back(Action::RIGHT);
    if (maze_.can_move(r, c, Action::DOWN))  actions.push_back(Action::DOWN);
    if (maze_.can_move(r, c, Action::LEFT))  actions.push_back(Action::LEFT);

    return actions;
}

Action QLearningAgent::best_action(int r, int c,
                   const std::vector<Action>& actions) const {
    Action best = actions[0];
    double best_q = q_[r][c][static_cast<int>(best)];

    for (Action a : actions) {
        double val = q_[r][c][static_cast<int>(a)];
        if (val > best_q) {
            best_q = val;
            best = a;
        }
    }
    return best;
}

Action QLearningAgent::choose_action(int r, int c){
    auto actions = available_actions(r, c);
    if (actions.empty())
        throw std::runtime_error("No available actions");

    std::uniform_real_distribution<> prob(0.0, 1.0);
    double p = prob(gen_);
    if (p < epsilon_) {
        // Исследование
        std::uniform_int_distribution<> dist(0, actions.size() - 1);
        return actions[dist(gen_)];
    } else {
        // Использование
        return best_action(r, c, actions);
    }
}

double QLearningAgent::reward(std::pair<int,int> s2) const {
    if (s2 == goal_) return 100.0;  // дошли до цели
    else return -1.0;               // обычный шаг
}

std::pair<int,int> QLearningAgent::move(std::pair<int,int> s, Action a) const {
    int r = s.first;
    int c = s.second;

    switch(a) {
        case Action::UP:
            if (maze_.can_move(r, c, Action::UP)) r--;
            break;
        case Action::RIGHT:
            if (maze_.can_move(r, c, Action::RIGHT)) c++;
            break;
        case Action::DOWN:
            if (maze_.can_move(r, c, Action::DOWN)) r++;
            break;
        case Action::LEFT:
            if (maze_.can_move(r, c, Action::LEFT)) c--;
            break;
    }
    return {r, c};
}


double QLearningAgent::max_q(std::pair<int,int> s) const {
    auto actions = available_actions(s.first, s.second);
    if (actions.empty()) return 0.0;

    double best = q_[s.first][s.second][static_cast<int>(actions[0])];
    for (Action a : actions) {
        double val = q_[s.first][s.second][static_cast<int>(a)];
        if (val > best) best = val;
    }
    return best;
}

void QLearningAgent::train(int episodes, int maxSteps){
    std::uniform_int_distribution<> rowDist(0, maze_.rows() - 1);
    std::uniform_int_distribution<> colDist(0, maze_.cols() - 1);

    for (int ep = 0; ep < episodes; ++ep) {
        std::pair<int,int> state = {rowDist(gen_), colDist(gen_)};

        for (int step = 0; step < maxSteps; ++step) {
            Action a = choose_action(state.first, state.second);

            std::pair<int,int> next = move(state, a);

            double r = reward(next);

            q_[state.first][state.second][static_cast<int>(a)] += alpha_ * (r + gamma_ * max_q(next) - q_[state.first][state.second][static_cast<int>(a)]);

            state = next;

            if (state == goal_) break;
        }
        epsilon_ *= 0.995;
        if (epsilon_ < 0.01) epsilon_ = 0.01;
    }
}

std::vector<std::pair<int,int>> QLearningAgent::solve(std::pair<int,int> start) const{
    if (start.first < 0 || start.first >= (int)maze_.rows() ||
        start.second < 0 || start.second >= (int)maze_.cols()) {
        throw std::runtime_error("Start is out of maze bounds");
    }

    std::vector<std::pair<int,int>> path;
    std::pair<int,int> state = start;

    path.push_back(state);

    const int maxSteps = maze_.rows() * maze_.cols() * 4; // запасной лимит

    int steps = 0;
    while (state != goal_) {
        steps++;
        if (steps > maxSteps) {
            throw std::runtime_error("Agent stuck or Q-table not properly trained");
        }

       
        auto actions = available_actions(state.first, state.second);
        if (actions.empty()) {
            throw std::runtime_error("No available actions from current state");
        }

        Action best = actions[0];
        double best_q = q_[state.first][state.second][static_cast<int>(best)];

        for (Action a : actions) {
            double val = q_[state.first][state.second][static_cast<int>(a)];
            if (val > best_q) {
                best_q = val;
                best = a;
            }
        }

    
        state = move(state, best);

        path.push_back(state);
    }

    return path;
}