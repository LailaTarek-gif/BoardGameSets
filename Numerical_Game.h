#pragma once
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Numerical Tic-Tac-Toe: player 1 uses the odd numbers (1,3,5,7,9),
// player 2 uses the even numbers (2,4,6,8). Each number is used once.
// Whoever completes a row, column or diagonal that adds up to 15 wins.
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

    // Same checks using just the player number (1 or 2), used by the AI
    bool is_win(int player) const;
    bool is_draw(int player) const;

    unique_ptr<Board<int>> clone() const override;
    vector<Move<int>> get_valid_moves(int symbol) const override;
};

// Smart AI (Minimax with limited depth)
class NumericalMinimaxPlayer : public Player<int> {
private:
    int minimax(NumericalBoard& board, int depth, bool my_turn) const;

public:
    NumericalMinimaxPlayer(string name, int symbol);

    optional<Move<int>> choose_move() override;
};

// Console input and output
class NumericalUI : public ConsoleUI<int> {
public:
    NumericalUI();

    void display_board_matrix(const vector<vector<int>>& matrix) const override;
    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int>& player) override;
};
