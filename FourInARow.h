#pragma once
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

// 6x7 board. A mark always goes to the lowest empty square of a column.
class FourBoard : public Board<char> {
public:
    FourBoard() : Board<char>(6, 7, ' ') {}

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<Board<char>> clone() const override;

    int lowest_row(int col) const;    // -1 if the column is full
};

// Smart AI (Minimax with limited depth)
class FourAIPlayer : public Player<char> {
private:
    int minimax(FourBoard& board, int depth, bool my_turn) const;

public:
    FourAIPlayer(string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    optional<Move<char>> choose_move() override;
};

// Console input
class FourConsoleUI : public ConsoleUI<char> {
public:
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
