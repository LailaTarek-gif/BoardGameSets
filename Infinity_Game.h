#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using namespace bgf;

// Infinity Tic-Tac-Toe: normal 3x3 game, but after the 7th move the oldest
// mark on the board disappears with every new move, so the game can go on forever.
class InfinityBoard : public Board<char> {
private:
    deque<pair<int, int>> history;   // placed marks, oldest first
    char winner = ' ';               // 'X' or 'O' once someone wins

    bool has_line(char s) const;

public:
    InfinityBoard() : Board<char>(3, 3, ' ') {}

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;   // always false
    vector<Move<char>> get_valid_moves(char symbol) const override;

    char get_winner() const { return winner; }
};


class InfinityUI : public ConsoleUI<char> {
public:
    InfinityUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
