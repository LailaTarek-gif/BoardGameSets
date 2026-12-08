#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <algorithm>
#include <random>
#include <optional>
#include "NumPlayer.h"
#include "Num_Move.h"
#include "board.h"

namespace nxo {
    constexpr int ODD_TEAM = 1;
    constexpr int EVEN_TEAM = 0;
    std::vector<int> all_numbers_for(int team) {
        if (team == ODD_TEAM) {
            return { 1, 3, 5, 7, 9 };
        }
        else {
            if (team == EVEN_TEAM)
                return { 2, 4, 6, 8 };
        }
    }

    std::vector<int> remaining_numbers(const bgf::Board<int>& board, int team) {
        std::vector<int> remaining = all_numbers_for(team);
        for (int r = 0; r < board.get_rows(); ++r)
            for (int c = 0; c < board.get_columns(); ++c)
                std::erase(remaining, board.get_cell(r, c));
        return remaining;
    }


    class NumericXORandomPlayer : public bgf::Player<int> {
    private:
        std::mt19937 rng{ std::random_device{}() };
        int team_;

    public:
        NumericXORandomPlayer(std::string name, int team)
            : bgf::Player<int>(std::move(name), team, bgf::PlayerType::RANDOM),
            team_(team) {
        }
        std::optional<bgf::Move<int>> choose_move() override {
            const bgf::Board<int>* board = this->get_board_ptr();
            if (!board) return std::nullopt;

            std::vector<int> nums = remaining_numbers(*board, team_);
            if (nums.empty()) return std::nullopt;

            std::vector<std::pair<int, int>> empties;
            for (int r = 0; r < board->get_rows(); ++r)
                for (int c = 0; c < board->get_columns(); ++c)
                    if (board->get_cell(r, c) == 0)
                        empties.emplace_back(r, c);
            if (empties.empty()) return std::nullopt;

            std::uniform_int_distribution<int> nDist(0, (int)nums.size() - 1);
            std::uniform_int_distribution<int> cDist(0, (int)empties.size() - 1);
            auto [r, c] = empties[cDist(rng)];
            return bgf::Move<int>(r, c, nums[nDist(rng)]);
        }
    };
}