#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <algorithm>
#include <random>
#include <optional>

namespace nxo {
    constexpr int ODD_TEAM;
    constexpr int EVEN_TEAM ;
    std::vector<int> all_numbers_for(int team) {}

    std::vector<int> remaining_numbers(const bgf::Board<int>& board, int team) {}


    class NumericXORandomPlayer : public bgf::Player<int> {
    private:
        std::mt19937 rng{ std::random_device{}() };
        int team_;

    public:
        NumericXORandomPlayer(std::string name, int team)
            : bgf::Player<int>(std::move(name), team, bgf::PlayerType::RANDOM),
            team_(team) {
        }
        std::optional<bgf::Move<int>> choose_move() override {}
    };
}