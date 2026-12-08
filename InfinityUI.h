#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

using namespace std;
using namespace bgf;

class InfinityUI : public ConsoleUI<char> {
public:
    InfinityUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
