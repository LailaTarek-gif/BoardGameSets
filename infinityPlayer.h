#pragma once
#include "board.h"
#include "BoardGame_Framework.h"

class XOInfinityPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    XOInfinityPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};