#pragma once
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class NumericalBoard : public Board<int> {
private:
    bool used[10];
    int movesCount;
    int lastPlayer;

    static int player_of(int number);   // odd -> 1, even -> 2
    bool has_line_15() const;

public:
    NumericalBoard();

    bool update_board(const Move<int>& move) override;
    bool undo_move(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_lose(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;

    bool is_win(int player) const;
    bool is_draw(int player) const;

    unique_ptr<Board<int>> clone() const override;
    vector<Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalUI : public ConsoleUI<int> {
public:
    NumericalUI();

    void display_board_matrix(const vector<vector<int>>& matrix) const override;
    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int>& player) override;
};
