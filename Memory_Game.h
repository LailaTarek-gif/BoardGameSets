#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;

// ==================== Board and rules ====================

namespace bgf {

    // Memory Tic-Tac-Toe: a normal 3x3 game, but every placed mark is shown
    // as a hidden character ('?'), so players must remember where everyone played.
    class MemoryTicTacToeBoard : public Board<char> {
    private:
        char blank_char;
        char hidden_char;

        bool has_three_in_a_row(char symbol) const;

    public:
        explicit MemoryTicTacToeBoard(char blank = ' ', char hidden = '?');

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        bool undo_move(const Move<char>& move) override;
        std::unique_ptr<Board<char>> clone() const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;

        // The real marks stay inside the board; the screen only gets '?' for them
        std::vector<std::vector<char>> get_display_matrix() const override;
    };

} // namespace bgf

// ==================== Console input and output ====================

// Hidden marks are drawn by the base ConsoleUI from the matrix returned by the
// board's get_display_matrix(), so the board decides what the players can see.
class MemoryUI : public ConsoleUI<char> {
public:
    MemoryUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
