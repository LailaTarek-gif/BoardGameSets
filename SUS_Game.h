#pragma once
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

// Board and rules. Player 1 places 'S', player 2 places 'U'.
class SUSBoard : public Board<char> {
private:
    int s_score = 0;
    int u_score = 0;
    int count_sus() const;   // number of S-U-S lines on the board

public:
    SUSBoard() : Board<char>(3, 3, ' ') {}

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;

    // My points minus the opponent's points
    int score_diff(char symbol) const { return symbol == 'S' ? s_score - u_score : u_score - s_score; }
    int get_score(char symbol) const { return symbol == 'S' ? s_score : u_score; }
    bool is_full() const { return n_moves == 9; }
};

// Smart AI (Minimax)
class SUSMinimaxPlayer : public Player<char> {
private:
    int minimax(SUSBoard& board, char turn) const;

public:
    SUSMinimaxPlayer(string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    optional<Move<char>> choose_move() override;
};

// Console input and output
class SUSConsoleUI : public ConsoleUI<char> {
private:
    const SUSBoard& board;   // used to show the score

public:
    SUSConsoleUI(const SUSBoard& board) : board(board) {}

    void display_board_matrix(const vector<vector<char>>& matrix) const override;
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
