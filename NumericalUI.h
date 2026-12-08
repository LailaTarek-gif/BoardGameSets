#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class NumericalUI : public bgf::ConsoleUI<int> {
public:
    NumericalUI();

    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
